#include <stdio.h>
#include <time.h>
#include <stdlib.h>
//tested on Ubuntu WSL2 on Windows 11
//processor: 11th Gen Intel(R) Core(TM) i7-1165G7 @ 2.80GHz
//base speed: 2,80 GHz
//cores: 4

// all caches have 64B lines
#define b 64
// L1 cache size - 320KB
// L1 cache lines - 5120 
#define s1 196608
// L2 cache size - 5120 KB
// L2 cache lines - 81920
#define s2 3145728
// L3 cache size - 12288 KB
// L3 cache lines - 196608
#define s3 16777216

#define arr2size s1*2
#define arr3size s2*2
#define arr4size s3*2*8

#define ITER 2200

void A(volatile char * array, long long size) {
    for (long long i = 0; i < size; i++) {
        array[i]++;
    }
}

void B(volatile char * array, long long size) {
    for (long long j = 0; j < b; j++) {
        for (long long i = 0; i < size / b; i++) {
            array[i * b + j]++; //skips multiple lines to counter prefetching
        }
    }
}


void C(volatile char * array, long long size) {
    long long index;
    for (long long j = 0; j < b; j++) {
        for (long long i = 0; i < size / b; i++) {
            array[i * b + j]++; 
        }
    }
}

void D(volatile char * array, long long size) {
    long long index;
    for (long long j = 0; j < b; j++) {
        for (long long i = 0; i < size / b; i++) {
            index = (i * b * 8 + j) % size;
            array[index]++; 
        }
    }
}

float timePerByteNs(float time, long long arraySize, int iterations) {
    return (time / (arraySize * iterations)) * 1000000000;
}

float throghput(float time, long long arraySize, int iterations) {
    return ((arraySize * iterations) / time) / 1000000;
}

int main() {
    volatile char * array1 = aligned_alloc(64, s1 * sizeof(char));
    volatile char * array2 = aligned_alloc(64, arr2size * sizeof(char));
    int i;
    unsigned long long sum = 0;
    clock_t start = clock(), end, duration1, duration2, duration3, duration4;
    //L1
    A(array1, s1); //loads cache
    for (i = 0; i < ITER; i++) {
        A(array1, s1);
    }
    end = clock();
    duration1 = end - start;
    printf("A:\ntime per byte = %fns\n", timePerByteNs((float)duration1 / CLOCKS_PER_SEC, s1, ITER) );
    printf("throughput = %f MB/s\n", throghput((float) duration1 / CLOCKS_PER_SEC, s1, ITER));
    for (i = 0; i < s1; i++) {
        sum += array1[i];
    }
    printf("sum %llu\n", sum);
    //L2
    B(array2, arr2size);
    start = clock();
    for (i = 0; i < ITER / (arr2size / s1); i++) {
        B(array2, arr2size);
    }
    end = clock();
    duration2 = end - start;
    printf("B:\ntime per byte = %fns\n", timePerByteNs((float)duration2 / CLOCKS_PER_SEC, arr2size, ITER / (arr2size / s1)) );
    printf("throughput = %f MB/s\n", throghput((float)duration2 / CLOCKS_PER_SEC, arr2size, ITER / (arr2size / s1)) );
    sum = 0;
    for (i = 0; i < arr2size; i++) {
        sum += array2[i];
    }
    printf("%llu\n", sum);
    //L3
    volatile char * array3 = aligned_alloc(64, (arr3size) * sizeof(char));
    for (i = 0; i < arr3size; i++) {
        array3[i] = 0;
    }
    start = clock();
    for (i = 0; i < ITER / ((arr3size) / s1); i++) {
        C(array3, arr3size);
    }
    end = clock();
    duration3 = end - start;
    printf("C:\ntime per byte = %fns\n", timePerByteNs((float)duration3 / CLOCKS_PER_SEC, arr3size, ITER / (arr3size / s1)) );
    printf("throughput = %f MB/s\n", throghput((float)duration3 / CLOCKS_PER_SEC, arr3size, ITER / (arr3size / s1)) );
    sum = 0;
    for (i = 0; i < s2 * 2; i++) {
        sum += array3[i];
    }
    printf("%llu\n", sum);
    free((void *) array3);
    //RAM
    volatile char * array4 = aligned_alloc(64, (arr4size) * sizeof(char));
    for (i = 0; i < arr4size; i++) {
        array4[i] = 0;
    }
    start = clock();
    for (i = 0; i < ITER / ((arr4size) / s1); i++) {
        D(array4, arr4size);
    }
    end = clock();
    duration4 = end - start;
    printf("D:\ntime per byte = %fns\n", timePerByteNs((float)duration4 / CLOCKS_PER_SEC, arr4size, ITER / (arr4size / s1)) );
    printf("throughput = %f MB/s\n", throghput((float)duration4 / CLOCKS_PER_SEC, arr4size, ITER / (arr4size / s1)) );
    sum = 0;
    for (i = 0; i < s3 * 2; i++) {
        sum += array4[i];
    }
    printf("%llu\n", sum);
    free((void *) array4);


    printf("t(L2)/t(L1) = %f\n", (float)duration2 / duration1);
    printf("t(L3)/t(L2) = %f\n", (float)duration3 / duration2);
    printf("t(RAM)/t(L3) = %f\n", (float)duration4 / duration3);
}