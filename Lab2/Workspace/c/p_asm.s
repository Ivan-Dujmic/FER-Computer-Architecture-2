.intel_syntax noprefix
.global addToN_asm

addToN_asm:
    push ebp
    mov ebp, esp

    mov ecx, [ebp+8]  /* counter <- n */
    mov eax, 0        /* sum <- 0 */
    
loop:
    cmp ecx, 1
    jl end            /* end if counter < 1 */
    add eax, ecx      /* sum += counter */
    sub ecx, 1        /* counter-- */
    jmp loop

end:
    leave
    ret
