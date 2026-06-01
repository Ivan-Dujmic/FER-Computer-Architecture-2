.intel_syntax noprefix
.global potprogram_asm

potprogram_asm:
    push ebp
    mov ebp, esp

    mov eax, [ebp+8]    /* a */
    add eax, [ebp+12]   /* b */
    imul eax, [ebp+16]  /* c */

    leave
    ret
