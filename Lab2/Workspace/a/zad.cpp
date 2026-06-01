// g++ -g -m32 -o zad zad.cpp zad.s -x c zad.c
// gcc -m32 -masm=intel -O0 -S zad.c -o zad_O0.s
// gcc -m32 -masm=intel -O1 -S zad.c -o zad_O1.s
// gcc -m32 -masm=intel -O2 -S zad.c -o zad_O2.s
// gcc -m32 -masm=intel -O3 -S zad.c -o zad_O3.s
// gcc -m32 -masm=intel -Ofast -S zad.c -o zad_Ofast.s

#include <iostream>

extern "C" int potprogram_asm(int, int, int);
extern "C" int potprogram_c(int, int, int);

int main() {
    std::cout << "ASM: " << potprogram_asm(3, 5, 6) << std::endl;
    std::cout << "C++: " << potprogram_c(3, 5, 6) << std::endl;
}