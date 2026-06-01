.intel_syntax noprefix
.global sum_x87

sum_x87:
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
    fld DWORD PTR [eax+4*ecx]
    fld DWORD PTR [ebx+4*ecx]
    faddp
    fstp DWORD PTR [edi+4*ecx]
    add ecx, 1
    jmp loop
    

end:
    pop edi
    pop ebx

    leave
    ret
