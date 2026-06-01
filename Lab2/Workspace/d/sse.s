.intel_syntax noprefix
.global sum_sse

sum_sse:
    push ebp
    mov ebp, esp

    push ebx
    push edi


    mov eax, [ebp+8]
    mov ebx, [ebp+12]
    mov ecx, 0
    mov edx, [ebp+16]
    mov edi, [ebp+20]

loop:
    cmp ecx, edx
    je end
    movaps xmm0, [eax+4*ecx]
    movaps xmm1, [ebx+4*ecx]
    addps xmm0, xmm1
    movaps [edi+4*ecx], xmm0
    add ecx, 4
    jmp loop


end:
    pop edi
    pop ebx

    leave
    ret
