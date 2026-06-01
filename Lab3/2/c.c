#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

/*
L2 unified (C/L/A)
512K/64/8 
*/

// gcc -O3 -march=native c.c -o c

#define CAPACITY 6 * 512 * 1024
#define LINES 64
#define ROWS 255
#define COLUMNS (CAPACITY / sizeof(int))

int main() {
    struct timespec start, end;

    // READ: ROWS then COLUMNS
    volatile int* arr1 = aligned_alloc(64, ROWS * CAPACITY);
    if (!arr1) {
        perror("alloc failed\n");
        return -1;
    }
    memset((void*)arr1, 0, ROWS * CAPACITY);

    clock_gettime(CLOCK_MONOTONIC, &start);

    volatile int sum1 = 0;
    for (size_t i = 0 ; i < ROWS ; i++) {
        for (size_t j = 0 ; j < COLUMNS ; j++) {
            sum1 += arr1[i*COLUMNS + j];
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
        
    free((void*)arr1);

    double cpuTimeUsed1 = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    // READ: COLUMNS then ROWS
    volatile int* arr2 = aligned_alloc(64, ROWS * CAPACITY);
    if (!arr2) {
        perror("alloc failed\n");
        return -1;
    }
    memset((void*)arr2, 0, ROWS * CAPACITY);

    clock_gettime(CLOCK_MONOTONIC, &start);

    volatile int sum2 = 0;
    for (size_t i = 0 ; i < COLUMNS ; i++) {
        for (size_t j = 0 ; j < ROWS ; j++) {
            sum2 += arr2[j*COLUMNS + i];
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
        
    free((void*)arr2);

    double cpuTimeUsed2 = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    // WRITE: ROWS then COLUMNS
    volatile int* arr3 = aligned_alloc(64, ROWS * CAPACITY);
    if (!arr3) {
        perror("alloc failed\n");
        return -1;
    }

    clock_gettime(CLOCK_MONOTONIC, &start);

    for (size_t i = 0 ; i < ROWS ; i++) {
        for (size_t j = 0 ; j < COLUMNS ; j++) {
            arr3[i*COLUMNS + j] = i*COLUMNS + j;
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
        
    free((void*)arr3);

    double cpuTimeUsed3 = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    // READ: COLUMNS then ROWS
    volatile int* arr4 = aligned_alloc(64, ROWS * CAPACITY);
    if (!arr4) {
        perror("alloc failed\n");
        return -1;
    }

    clock_gettime(CLOCK_MONOTONIC, &start);

    for (size_t i = 0 ; i < COLUMNS ; i++) {
        for (size_t j = 0 ; j < ROWS ; j++) {
            arr4[j*COLUMNS + i] = j*COLUMNS + i;
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
        
    free((void*)arr4);

    double cpuTimeUsed4 = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    // READ&WRITE: ROWS then COLUMNS
    volatile int* arr51 = aligned_alloc(64, ROWS * CAPACITY);
    volatile int* arr52 = aligned_alloc(64, ROWS * CAPACITY);
    volatile int* arr53 = aligned_alloc(64, ROWS * CAPACITY);
    if (!arr51 || !arr52 || !arr53) {
        perror("alloc failed\n");
        return -1;
    }
    memset((void*)arr52, 0, ROWS * CAPACITY);
    memset((void*)arr53, 0, ROWS * CAPACITY);

    clock_gettime(CLOCK_MONOTONIC, &start);

    for (size_t i = 0 ; i < ROWS ; i++) {
        for (size_t j = 0 ; j < COLUMNS ; j++) {
            arr51[i*COLUMNS + j] = arr52[i*COLUMNS + j] + arr53[i*COLUMNS + j];
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
        
    free((void*)arr51);
    free((void*)arr52);
    free((void*)arr53);

    double cpuTimeUsed5 = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    // READ&WRITE: COLUMNS then ROWS
    volatile int* arr61 = aligned_alloc(64, ROWS * CAPACITY);
    volatile int* arr62 = aligned_alloc(64, ROWS * CAPACITY);
    volatile int* arr63 = aligned_alloc(64, ROWS * CAPACITY);
    if (!arr61 || !arr62 || !arr63) {
        perror("alloc failed\n");
        return -1;
    }
    memset((void*)arr62, 0, ROWS * CAPACITY);
    memset((void*)arr63, 0, ROWS * CAPACITY);

    clock_gettime(CLOCK_MONOTONIC, &start);

    for (size_t i = 0 ; i < COLUMNS ; i++) {
        for (size_t j = 0 ; j < ROWS ; j++) {
            arr61[j*COLUMNS + i] = arr62[j*COLUMNS + i] + arr63[j*COLUMNS + i];
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
        
    free((void*)arr61);
    free((void*)arr62);
    free((void*)arr63);

    double cpuTimeUsed6 = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    // RESULTS
    printf("Sum: %d | READ: ROWS then COLUMNS time: %lfs\n", sum1, cpuTimeUsed1);
    printf("Sum: %d | READ: COLUMNS then ROWS time: %lfs\n", sum2, cpuTimeUsed2);
    printf("READ t2/t1 = %lf\n\n", cpuTimeUsed2 / cpuTimeUsed1);

    printf("WRITE: ROWS then COLUMNS time: %lfs\n", cpuTimeUsed3);
    printf("WRITE: COLUMNS then ROWS time: %lfs\n", cpuTimeUsed4);
    printf("WRITE t2/t1 = %lf\n\n", cpuTimeUsed4 / cpuTimeUsed3);

    printf("READ&WRITE: ROWS then COLUMNS time: %lfs\n", cpuTimeUsed5);
    printf("READ&WRITE: COLUMNS then ROWS time: %lfs\n", cpuTimeUsed6);
    printf("READ&WRITE t2/t1 = %lf\n\n", cpuTimeUsed6 / cpuTimeUsed5);

    return 0;
}