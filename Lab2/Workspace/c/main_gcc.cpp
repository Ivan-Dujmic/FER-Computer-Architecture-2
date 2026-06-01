#include <iostream>

extern "C" int addToN_asm(int);

int addToN_C(int n) {
    int sum = 0;

    for (int i = n ; i > 0 ; i--) {
        sum += i;
    }

    return sum;
}

int main() {
    std::cout << "ASM: " << addToN_asm(0) << std::endl;
    std::cout << "C++: " << addToN_C(0) << std::endl;

    std::cout << "ASM: " << addToN_asm(6) << std::endl;
    std::cout << "C++: " << addToN_C(6) << std::endl;
}