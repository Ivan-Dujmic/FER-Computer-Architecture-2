/* gcc -m32 -o zad zad.s */

.intel_syntax noprefix
.global main

main:
    /* eax <- 42 */
    mov eax, 42

    /* ebx <- 0x42 */
    mov ebx, 0x42

    /* edx <- something */
    mov edx, 0xABCD1234

    /* edx_upper16 <- 0xFFFF */
    or edx, 0xFFFF0000

    /* edx <- something */
    mov edx, 0xABCD1234

    /* edx_upper16 <- 0xFFFF */
    push edx
    mov edx, 0xFFFF0000
    or edx, [esp]
    pop ecx

    ret
