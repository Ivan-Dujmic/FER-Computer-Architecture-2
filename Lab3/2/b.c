/*
L1 data (C/L/A)          | L1 instruction (C/L/A)   | L2 unified (C/L/A)       | L3 unified (C/L/A)           
-------------------------+--------------------------+--------------------------+--------------------------
32K/64/8                 | 32K/64/8                 | 512K/64/8                | 16384K/64/16     

AMD Ryzen 5 6600HS Creator Edition
x86_64
Byte Order: Little Endian
CPUs: 12
CPU max MHz: 4566,0000

Caches (sum of all):  
    L1d: 192 KiB (6 instances)
    L1i: 192 KiB (6 instances)
    L2:  3 MiB (6 instances)
    L3:  16 MiB (1 instance)

*/

// gcc -O3 -march=native b.c -o b

#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

int main() {
    size_t sizes[] = {  // Cache sizes in bytes
        6 * 32 * 1024,
        2 * 6 * 32 * 1024,
        2 * 6 * 512 * 1024,
        2 * 16384 * 1024
    };

    size_t steps[] = {  // Steps in bytes
        1,
        64,
        64,
        64
    };

    size_t iters[] = {  // Number of iterations to do for each test
        7500,
        240000,
        15000,
        4000
    };

    size_t delta = 1;   // Multiply all sizes and steps in order to negate the effects of prefetching

    volatile int magic = 23;

    double nsPerDataArr[4];

    printf("delta = %ld\n\n", delta);
    for (size_t test = 0 ; test < sizeof(sizes) / sizeof(sizes[0]) ; test++) {
        size_t size = sizes[test] * delta;
        size_t step = steps[test] * delta;
        size_t iter = iters[test];

        struct timespec start, end;
        double cpuTimeUsedNs;

        volatile unsigned char* arr = aligned_alloc(64, size);   // Allocate size bytes of memory on heap, where the array start is aligned to 64 bytes (line size)
        if (!arr) {
            perror("alloc failed\n");
            return -1;
        }
        memset((void*)arr, 0, size);   // Set each byte of arr to 0

        clock_gettime(CLOCK_MONOTONIC, &start);
        for (size_t i = 0 ; i < iter ; i++) {
            for (size_t j = 0 ; j < size ; j+=step) {
                arr[j]++;
            }
        }
        clock_gettime(CLOCK_MONOTONIC, &end);
        
        free((void*)arr);

        cpuTimeUsedNs = (end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec);
        char testName = (int)('A') + test;
        size_t numData = iter * size / step;
        double nsPerData = (cpuTimeUsedNs / numData);
        double MBPerS = (numData / (1024*1024)) / (cpuTimeUsedNs / 1e9);

        printf("%c:\n%.3lf ns/data\n%lf MB/s\n\n", testName, nsPerData, MBPerS);

        nsPerDataArr[test] = nsPerData;
    }

    printf("Data access time comparisons:\n");
    printf("L2/L1 = %lf\n", nsPerDataArr[1] / nsPerDataArr[0]);
    printf("L3/L2 = %lf\n", nsPerDataArr[2] / nsPerDataArr[1]);
    printf("RAM/L3 = %lf\n", nsPerDataArr[3] / nsPerDataArr[2]);

    return 0;
}