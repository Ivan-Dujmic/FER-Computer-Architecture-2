// Ubuntu 24
// AMD GPU
// gcc matrix_mult.c -o matrix_mult -lOpenCL -std=gnu99 -Wall

#define N 2048
#define M 2048
#define K 2048

#define CL_USE_DEPRECATED_OPENCL_1_2_APIS  // clCreateCommandQueue
#define CL_USE_DEPRECATED_OPENCL_1_1_APIS  // clUnloadCompiler

#include <CL/cl.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CL_CHECK(_expr)                                                          \
    do {                                                                         \
        cl_int _err = _expr;                                                     \
        if (_err == CL_SUCCESS) break;                                           \
        fprintf(stderr, "OpenCL Error: '%s' returned %d!\n", #_expr, (int)_err); \
        abort();                                                                 \
    } while (0)

void* CL_CHECK_ERR(void* _val, char* msg) {
    if (_val != NULL) return _val;
    fprintf(stderr, "OpenCL Error: %s\n", msg);
    abort();
    return NULL;
}

void pfnNotify(const char *errinfo, const void *private_info, size_t cb, void *user_data) {
   fprintf(stderr, "OpenCL Error (via pfn_notify): %s\n", errinfo);
}

char* loadKernel(const char* filename, size_t* source_size) {
    if (!source_size) {
        perror("source_size");
        return NULL;
    }

    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("fopen");
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    size_t size = ftell(file);
    rewind(file);

    char* source = (char*)malloc(sizeof(char) * (size + 1));
    if (!source) {
        fclose(file);
        perror("malloc");
        return NULL;
    }

    fread(source, sizeof(char), size, file);
    fclose(file);
    source[size] = '\0';
    *source_size = size;

    return source;
}

double eventTimeUS(cl_event event)
{
    cl_ulong begin, end;
    CL_CHECK(clGetEventProfilingInfo(event, CL_PROFILING_COMMAND_START, sizeof(begin), &begin, NULL));
    CL_CHECK(clGetEventProfilingInfo(event, CL_PROFILING_COMMAND_END, sizeof(end), &end, NULL));
    return (end - begin) * 1e-3;
}

void multiplyMatrices(float* A, float* B, float* C, size_t n, size_t m, size_t k) {
    for (size_t i = 0 ; i < n ; i++) {
        for (size_t j = 0 ; j < k ; j++) {
            float sum = 0.0f;
            for (size_t l = 0 ; l < m ; l++) {
                sum += A[i * m + l] * B[l * k + j];
            }
            C[i * k + j] = sum;
        }
    }
}

int main() {
    srand(time(0));

    const uint n = N, m = M, k = K;
    float* A = (float*)malloc(sizeof(float) * n * m);   // First operand matrix
    float* B = (float*)malloc(sizeof(float) * m * k);   // Second operand matrix
    float* C = (float*)malloc(sizeof(float) * n * k);   // GPU result matrix
    float* D = (float*)malloc(sizeof(float) * n * k);   // CPU  result matrix

    if (!A || !B || !C || !D) {
        fprintf(stderr, "Failed to allocate memory for matrices!\n");
        exit(-1);
    }

    for (uint i = 0 ; i < n * m ; i++) {
        A[i] = (float)rand() / (float)RAND_MAX * 15.0;
    }

    for (uint i = 0 ; i < m * k ; i++) {
        B[i] = (float)rand() / (float)RAND_MAX * 15.0;
    }

    cl_platform_id platform;
    cl_device_id device;

    CL_CHECK(clGetPlatformIDs(1, &platform, NULL));
    CL_CHECK(clGetDeviceIDs(platform, CL_DEVICE_TYPE_GPU, 1, &device, NULL));

    cl_int _err = CL_INVALID_VALUE;
    cl_context context = (cl_context)CL_CHECK_ERR(clCreateContext(NULL, 1, &device, &pfnNotify, NULL, &_err), "context");

    size_t source_size;
    const char* source = loadKernel("matrix_mult.cl", &source_size);

    if (!source) {
        exit(-1);
    }

    cl_program program = (cl_program)CL_CHECK_ERR(clCreateProgramWithSource(context, 1, &source, NULL, &_err), "program");

    if (clBuildProgram(program, 1, &device, "", NULL, NULL) != CL_SUCCESS) {
        char buffer[10240];
        clGetProgramBuildInfo(program, device, CL_PROGRAM_BUILD_LOG, sizeof(buffer), buffer, NULL);
        fprintf(stderr, "CL Compilation Error:\n%s", buffer);
        exit(-1);
    }

    cl_command_queue queue = (cl_command_queue)CL_CHECK_ERR(clCreateCommandQueue(context, device, CL_QUEUE_PROFILING_ENABLE, &_err), "queue");
    cl_mem ABuffer = (cl_mem)CL_CHECK_ERR(clCreateBuffer(context, CL_MEM_READ_ONLY, sizeof(float) * n * m, NULL, &_err), "abuffer");
    cl_mem BBuffer = (cl_mem)CL_CHECK_ERR(clCreateBuffer(context, CL_MEM_READ_ONLY, sizeof(float) * m * k, NULL, &_err), "bbuffer");
    cl_mem CBuffer = (cl_mem)CL_CHECK_ERR(clCreateBuffer(context, CL_MEM_WRITE_ONLY, sizeof(float) * n * k, NULL, &_err), "cbuffer");

    struct timespec timeGPUWriteBegin, timeGPUWriteEnd;
    clock_gettime(CLOCK_MONOTONIC, &timeGPUWriteBegin);
    CL_CHECK(clEnqueueWriteBuffer(queue, ABuffer, CL_TRUE, 0, sizeof(float) * n * m, A, 0, NULL, NULL));
    CL_CHECK(clEnqueueWriteBuffer(queue, BBuffer, CL_TRUE, 0, sizeof(float) * m * k, B, 0, NULL, NULL));
    clFinish(queue);
    clock_gettime(CLOCK_MONOTONIC, &timeGPUWriteEnd);
    cl_event eventKernel, eventRead;
    cl_kernel kernel = (cl_kernel)CL_CHECK_ERR(clCreateKernel(program, "calculateMatrixMultCell", &_err), "kernel");
    CL_CHECK(clSetKernelArg(kernel, 0, sizeof(ABuffer), &ABuffer));
    CL_CHECK(clSetKernelArg(kernel, 1, sizeof(BBuffer), &BBuffer));
    CL_CHECK(clSetKernelArg(kernel, 2, sizeof(CBuffer), &CBuffer));
    CL_CHECK(clSetKernelArg(kernel, 3, sizeof(uint), &n));
    CL_CHECK(clSetKernelArg(kernel, 4, sizeof(uint), &m));
    CL_CHECK(clSetKernelArg(kernel, 5, sizeof(uint), &k));
    size_t globalWorkSize[2] = {n, k};
    size_t localWorkSize[2] = {8, 8};
    
    CL_CHECK(clEnqueueNDRangeKernel(queue, kernel, 2, NULL, globalWorkSize, localWorkSize, 0, NULL, &eventKernel));
    CL_CHECK(clEnqueueReadBuffer(queue, CBuffer, CL_TRUE, 0, sizeof(float) * n * k, C, 0, NULL, &eventRead));

    CL_CHECK(clWaitForEvents(1, &eventRead));

    double timeGPUKernel = eventTimeUS(eventKernel);
    double timeGPURead = eventTimeUS(eventRead);

    CL_CHECK(clReleaseEvent(eventKernel));
    CL_CHECK(clReleaseEvent(eventRead));
    CL_CHECK(clReleaseMemObject(ABuffer));
    CL_CHECK(clReleaseMemObject(BBuffer));
    CL_CHECK(clReleaseMemObject(CBuffer));
    CL_CHECK(clReleaseKernel(kernel));
    CL_CHECK(clReleaseCommandQueue(queue));
    CL_CHECK(clReleaseProgram(program));
    CL_CHECK(clReleaseContext(context));
    CL_CHECK(clReleaseDevice(device));

    clock_t timeCPUBegin = clock();
    multiplyMatrices(A, B, D, n, m, k);
    clock_t timeCPUEnd = clock();

    // printf("\nA:\n");
    // for (size_t i = 0 ; i < n ; i++) {
    //     for (size_t j = 0 ; j < m ; j++) {
    //         printf("%f ", C[i * m + j]);
    //     }
    //     printf("\n");
    // }

    // printf("\nB:\n");
    // for (size_t i = 0 ; i < m ; i++) {
    //     for (size_t j = 0 ; j < k ; j++) {
    //         printf("%f ", C[i * k + j]);
    //     }
    //     printf("\n");
    // }

    // printf("\nC:\n");
    // for (size_t i = 0 ; i < n ; i++) {
    //     for (size_t j = 0 ; j < k ; j++) {
    //         printf("%f ", C[i * k + j]);
    //     }
    //     printf("\n");
    // }

    // printf("\nD:\n");
    // for (size_t i = 0 ; i < n ; i++) {
    //     for (size_t j = 0 ; j < k ; j++) {
    //         printf("%f ", D[i * k + j]);
    //     }
    //     printf("\n");
    // }

    free(A);
    free(B),
    free(C);
    free(D);

    double timeGPUWrite = (timeGPUWriteEnd.tv_sec * 10e6 + timeGPUWriteEnd.tv_nsec * 10e-3) - (timeGPUWriteBegin.tv_sec * 10e6 + timeGPUWriteBegin.tv_nsec * 10e-3);
    double timeGPU = timeGPUWrite + timeGPUKernel + timeGPURead;
    double timeCPU = (double)(timeCPUEnd - timeCPUBegin);

    FILE* resultsFile = fopen("results.txt", "a");
    fprintf(resultsFile, "%u x %u & %u x %u\nGPU: %.0lf + %.0lf + %.0lf = %.0lf\nCPU: %.0lf\n\n", n, m, m, k, timeGPUWrite, timeGPUKernel, timeGPURead, timeGPU, timeCPU);
    fclose(resultsFile);

    return 0;
}