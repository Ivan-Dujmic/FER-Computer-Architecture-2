#include <stdio.h>

extern "C" void dotproduct_asm(float*, float*, int, float*);

int main() {
    int n = 3;
    float a[] = {1.0, -2.0, 1.0};
    float b[] = {3.0, 2.0, -2.0};
    float rezultat = 0.0;

    dotproduct_asm(a, b, n, &rezultat);
    printf("%f\n", rezultat);
}