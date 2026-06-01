/*
Napisati program za množenje dviju matrica sa pohranom rezultata u treću matricu. Koliko
promašaja L1 memorije očekujemo za množenje matrica A i B tipa double dimenzija A(8 x 8), B(8 x
16), C(8 x 16). Objasniti i izračunati.
Pretpostaviti da se matrice A,B i C inicijalno nalaze u L2 memoriji (početak svake matrice je poravnat
a početkom linije), te da je L1 memorija dovoljno velika da se sve tri matrice mogu istovremeno
nalaziti u njoj. Veličina linije u L1 i L2 je 64B.
*/

#include <stdlib.h>
#include <stdio.h>

int main() {
    size_t n1, m1;
    printf("Enter matrix A dimensions: ");
    if (scanf("%ld %ld", &n1, &m1) != 2) {
        printf("Invalid inputs!\n");
        return -1;
    };

    size_t n2, m2;
    printf("Enter matrix B dimensions: ");
    if (scanf("%ld %ld", &n2, &m2) != 2) {
        printf("Invalid inputs!\n");
        return -1;
    };

    if (m1 != n2) {
        printf("Matrices can't be multiplied!\n2");
        return -1;
    }

    double* a = (double*)malloc(n1 * m1 * sizeof(double));
    double* b = (double*)malloc(n2 * m2 * sizeof(double));
    double* c = (double*)malloc(n1 * m2 * sizeof(double));

    if (!a || !b || !c) {
        printf("Failed to allocate memory for matrices!\n");
        return -1;
    }

    memset(c, 0, n1 * m2 * sizeof(double));

    for (size_t row = 0 ; row < n1 ; row++) {
        for (size_t column = 0 ; column < m1 ; column++) {
            printf("A(%ld, %ld): ", row, column);
            if (scanf("%lf", &a[row * m1 + column]) != 1) {
                printf("Invalid input!\n");
                return -1;
            };
        }
    }

    for (size_t row = 0 ; row < n2 ; row++) {
        for (size_t column = 0 ; column < m2 ; column++) {
            printf("B(%ld, %ld): ", row, column);
            if (scanf("%lf", &b[row * m2 + column]) != 1) {
                printf("Invalid input!\n");
                return -1;
            };
        }
    }

    for (size_t row = 0 ; row < n1 ; row++) {
        for (size_t column = 0 ; column < m2 ; column++) {
            for (size_t elem = 0 ; elem < m1 ; elem++) {
                c[row * m2 + column] += (a[row * m1 + elem] * b[elem * m2 + column]);
            }

            printf("%.3lf ", c[row * m2 + column]);
        }
        printf("\n");
    }

    

    return 0;
}