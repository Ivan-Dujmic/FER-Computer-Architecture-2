#include <stdio.h>

int main() {
    int x = 0x12345678;
    unsigned char* c = (unsigned char*)(&x);
    if (*c == 0x12) printf("Big endian\n");
    else if (*c == 0x78) printf("Little endian\n");
    else printf("???\n");

    return 0;
}