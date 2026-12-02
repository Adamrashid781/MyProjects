# lab5.asm
# Sadam Rashid

.intel_syntax noprefix
.data

Greeting: 
	.ascii "Welcome to Jpe Gunchy's Pizza Party!\n\0\n\0"


Ordered:
	.ascii "How many pineapple pizzas did you buy?\n\0"

NotOrdered:
	.ascii "How many non-pineapple pizzas did you buy?\n\0"

Slices:
	.ascii "How many slices per pizza?\n\0"

Total1:
	.ascii "Total slices of pizza: \0"

Shared:
	.ascii "How many people will share it?\n\0"

Div1:
	.ascii "Everyone gets \0"
Div2:
	.ascii " slices.\n\0"
NewLine:
	.ascii "\n\0"
.text
.global Main

Main:
	lea rdx, Greeting
	call PrintString

	lea rdx, Ordered
	call PrintString
	call ScanInteger

	#call PrintInteger
	# Moving how many pizzas are bought into r10
	mov  r10, rdx

	#Asking how many pizzas not ordered
	lea rdx, NotOrdered
	call PrintString
	call ScanInteger
	#moving pizzas without pinneapple into r11
	mov r11, rdx

	#Asking how many slices per pizza
	lea rdx, Slices
	call PrintString
	call ScanInteger
#	call PrintInteger

	#Begin adding  pizzas ordered and move to r10
	ADD r10, r11

	#multiply r10(ammount of pizzas) by slices in rdx
	IMUL rdx, r10     #Then store amount of slices in rdx

	#moving total slices from rdx to r12
	mov r12, rdx
#	lea rdx, NewLine
#	call PrintRegisters



	# Printing out how many slices in total
	lea rdx, Total1
	call PrintString

	mov rdx, r12
	call PrintInteger

	lea rdx, NewLine
	call PrintString


	# ASking how many people are eating
	lea rdx, Shared
	call PrintString
	call ScanInteger
	call PrintInteger

	#moving number os people into r13
	mov r13, rdx

	mov rax, r12
	mov rbx, r13
	xor rdx, rdx
	#call PrintRegisters
	div rbx
	mov rdx, rbx
	#moving slices per person to r14
	mov r14, rdx

	lea rdx, NewLine
	call PrintString

	lea rdx, Div1
	call PrintString
	mov rdx, r14
	call PrintInteger
	lea rdx, Div2
	call PrintString
	#mov rdx, 999
	#call PrintRegisters
	#call PrintInteger
	#mov rdx, r10
	#call PrintInteger
	#call PrintRegisters

	Call End
End:
	call EndProgram
