#include <iostream>
#include <chrono>

extern "C" void sum_c(float const*, float const*, int, float*);
extern "C" void sum_x87(float const*, float const*, int, float*);
extern "C" void sum_sse(float const*, float const*, int, float*);

int main() {
    int n = 8;
    __attribute__ ((aligned(32))) float u[8] = {1,2,3,4,5,6,7,8};
    __attribute__ ((aligned(32))) float v[8] = {-1,0,5,2,3,6,11,5};
    __attribute__ ((aligned(32))) float w[8];
    __attribute__ ((aligned(32))) float x[8];
    __attribute__ ((aligned(32))) float y[8];

    auto start = std::chrono::high_resolution_clock::now();
    sum_x87(u, v, n, w);
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    std::cout << "Time taken: " << duration.count() << " nanoseconds\n";

    start = std::chrono::high_resolution_clock::now();
    sum_sse(u, v, n, y);
    end = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    std::cout << "Time taken: " << duration.count() << " nanoseconds\n";

    start = std::chrono::high_resolution_clock::now();
    sum_c(u, v, n, x);
    end = std::chrono::high_resolution_clock::now();
    duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    std::cout << "Time taken: " << duration.count() << " nanoseconds\n";

    for(int i = 0; i < n; ++i) {
        std::cout << w[i] << " ";
    }

    std::cout << std::endl;


    for(int i = 0; i < n; ++i) {
        std::cout << x[i] << " ";
    }

    std::cout << std::endl;

    for(int i = 0; i < n; ++i) {
        std::cout << y[i] << " ";
    }

    std::cout << std::endl;

    return 0;
}