__kernel void calculateMatrixMultCell(__global const float* A, __global const float* B, __global float* C, const uint n, const uint m, const uint k) {
    size_t i = get_global_id(0);
    size_t j = get_global_id(1);

    float sum = 0.0f;
    for (size_t l = 0 ; l < m ; l++) {
        sum += A[i * m + l] * B[l * k + j];
    }
    
    C[i * k + j] = sum;
}