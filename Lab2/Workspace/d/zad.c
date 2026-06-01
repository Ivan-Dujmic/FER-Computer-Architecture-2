void sum_c(float const* A, float const* B, int count, float *R) {
    for (int i = 0 ; i < count ; i++) {
        R[i] = A[i] + B[i];
    }
}