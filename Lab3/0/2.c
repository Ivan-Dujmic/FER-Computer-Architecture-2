/*
Napisati program za transponiranje matrice.
Potrebno je učitati dimenzije matrice i sve elemente matrice.
Transponirana matrica je ona kojoj se zamijene reci stupci.
*/

#include <stdio.h>
#include <stdlib.h>

int main() {
    printf("Matrix dimensions: ");
    size_t n, m;
    if (scanf("%ld %ld", &n, &m) != 2) {
        printf("Invalid inputs!\n");
        return -1;
    }

    double* a = (double*)malloc(n * m * sizeof(double));
    double* b = (double*)malloc(n * m * sizeof(double));
    if (!a || !b) {
        printf("Failed to allocate memory for matrices!\n");
        return -1;
    }
    
    for (size_t row = 0 ; row < n ; row++) {
        for (size_t column = 0 ; column < m ; column++) {
            printf("A(%ld, %ld): ", row, column);
            if (scanf("%lf", &a[row * m + column]) != 1) {
                printf("Invalid input!\n");
                return -1;
            }
        }
    }

    for (size_t row = 0 ; row < n ; row++) {
        for (size_t column = 0 ; column < m ; column++) {
            b[column * n + row] = a[row * m + column];
        }
    }

    for (size_t row = 0 ; row < m ; row++) {
        for (size_t column = 0 ; column < n ; column++) {
            printf("%lf ", b[row * n + column]);
        }
        printf("\n");
    }

    return 0;
}