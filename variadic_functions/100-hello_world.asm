bits 64
global main

section .rodata
message: db "Hello, World", 10
message_len equ $ - message

section .text
main:
	mov eax, 1
	mov edi, 1
	lea rsi, [rel message]
	mov edx, message_len
	syscall

	xor eax, eax
	ret

section .note.GNU-stack noalloc noexec nowrite progbits
