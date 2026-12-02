
# lab7.asm
# Sadam Rashid


.intel_syntax noprefix
.data 

greeting:
	.ascii "Hello, World!\n\n\0"
length1:
	.quad 15
myName:
	.ascii "Sadam Rashid\n\n\0"
length2:
	.quad 25
activity:
	.ascii "I am going to visit my Fiance over spring break!\n\n\0"
length3:
	.quad 45

.text
.global _start

_start:

# Print Hello World

	lea r8, greeting
	mov r9, length1
	call write

# Print my name
	lea r8, myName
	mov r9, length2
	call write

# Print spring break plans
	lea r8, activity
	mov r9, length3
	call write


# Exit program call
	call exit

write:
	#backing up rax, rsi, rdi, rdx
	mov r10, rax
	mov r11, rdi
	mov r12, rsi
	mov r13, rdx

	# Set registers for the sys call
	mov rax, 1
	mov rdi, 1
	mov rsi, r8
	mov rdx, r9


	# Restor rax,rdi, rsi, rdx to original state after the system call
	mov rax, r10
	mov rdi, r11
	mov rsi, r12
	mov rdx, r13

	# return abck to main
	ret

exit:
	#backup rax, rdi, rsi, rdx
	mov r10, rax
	mov r11, rdi
	mov r12, rsi
	mov r13, rdx

	#set registers for system call
	mov rax, 60
	xor rdi, rdi
	xor rsi, rsi
	xor rdx, rdx
	syscall

	# restore rax, rdi, rsi, rdx to the original state after the system call
	mov rax, r10
	mov rdi, r11
	mov rsi, r12
	mov rdx, r13

	# return back to main
	ret
