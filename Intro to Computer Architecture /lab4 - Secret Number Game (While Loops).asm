
# Lab4 - while loops
# Sadam Rashid

.intel_syntax noprefix

.data

Greeting:
	.ascii "Welcome to Secrete Numbers!\n\0"

NewLine:
	.ascii "\n\0"

Prompt:
	.ascii "Please enter the secrete number...\n\0"
Part1:
	.ascii "You have \0"
Part2:
	.ascii " guess(es) left\n\0"

Guess:
	.ascii "Guess: \0"

TooBig:
	.ascii "Nah thats too big of a number.\n\0"

TooSmall:
	.ascii "Brotha ehhhh thats too small.\n\0"

Correct:
	.ascii "Correct, you have guessed the secrete number!\n\0"

Incorrect:
	.ascii "Sadly you have run out of guesses, try again!\n\0"


.text
.global Main

Main:
	lea rdx, Greeting
	call PrintString
	lea rdx, Prompt
	call PrintString


	mov rcx, 10
	mov rdx, 100
	call GetRandom
	add rax, 1
	mov rax, rdx

While:
	lea rdx, NewLine
	call PrintString


	lea rdx, Part1
	call PrintString
	mov rdx, rcx
	call PrintInteger
	lea rdx, Part2
	call PrintString

	dec rcx
	cmp rcx, 0
	jle Fail

	lea rdx, Guess
	call PrintString
	call ScanInteger
	cmp rdx, rax

	jg Greater
	jl Less
	je End



Greater:
	lea rdx, TooBig
	call PrintString
	jmp While

Less:
	lea rdx, TooSmall
	call PrintString
	jmp While


Fail:
	lea rdx, Incorrect
	call PrintString
	call EndProgram
End:
	lea rdx, Correct
	call PrintString
	call EndProgram
