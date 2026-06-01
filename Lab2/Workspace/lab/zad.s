.intel_syntax noprefix
.global dotproduct_asm

dotproduct_asm:
    push ebp
    mov ebp, esp
    push ebx
    push edi

    mov eax, [ebp+8]
    mov ebx, [ebp+12]
    mov ecx, 0
    mov edx, [ebp+16]
    mov edi, [ebp+20]

    fld DWORD PTR[edi]
loop:
    cmp ecx, edx
    je end
    fld DWORD PTR [eax+4*ecx]
    fld DWORD PTR [ebx+4*ecx]
    fmulp
    faddp
    add ecx, 1
    jmp loop

end:
    fstp DWORD PTR [edi]
    pop edi
    pop ebx 
    leave
    ret
