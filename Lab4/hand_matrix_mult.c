#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    size_t n, m, k;
    printf("n m k: ");
    scanf("%ld %ld %ld", &n, &m, &k);

    float* A = (float*)malloc(sizeof(float) * n * m);
    float* B = (float*)malloc(sizeof(float) * m * k);
    float* C = (float*)malloc(sizeof(float) * n * k);

    memset(C, 0, sizeof(float) * n * k);

    if (!A || !B || !C) {
        printf("Failed to allocate memory for matrices\n");
        exit(1);
    }

    for (size_t i = 0 ; i < n ; i++) {
        for (size_t j = 0 ; j < m ; j++) {
            printf("A[%ld][%ld] = ", i, j);
            scanf("%f", &A[i * m + j]);
        }
    }

    for (size_t i = 0 ; i < m ; i++) {
        for (size_t j = 0 ; j < k ; j++) {
            printf("B[%ld][%ld] = ", i, j);
            scanf("%f", &B[i * k + j]);
        }
    }

    multiplyMatrices(A, B, C, n, m, k);

    printf("\nC:\n");
    for (size_t i = 0 ; i < n ; i++) {
        for (size_t j = 0 ; j < k ; j++) {
            printf("%f ",  C[i * k + j]);
        }
        printf("\n");
    }
    

    return 0;
}