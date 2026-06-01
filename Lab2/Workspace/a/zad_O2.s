	.file	"zad.c"
	.intel_syntax noprefix
	.text
	.p2align 4
	.globl	potprogram_c
	.type	potprogram_c, @function
potprogram_c:
.LFB0:
	.cfi_startproc
	mov	eax, DWORD PTR 8[esp]
	add	eax, DWORD PTR 4[esp]
	imul	eax, DWORD PTR 12[esp]
	ret
	.cfi_endproc
.LFE0:
	.size	potprogram_c, .-potprogram_c
	.ident	"GCC: (Ubuntu 13.3.0-6ubuntu2~24.04) 13.3.0"
	.section	.note.GNU-stack,"",@progbits
