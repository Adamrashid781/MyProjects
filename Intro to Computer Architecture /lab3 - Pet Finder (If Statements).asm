.intel_syntax noprefix

.data

Prompt:
	.ascii "Welcome to Pet Finder\n\0"

Question1:
	.ascii "Do you want an affectionate pet? (1. YES, 2. NO)\0"

Question2:
	.ascii "Do you want to bring it on trips? (1. YES, 2. NO)\0"

Question3:
	.ascii "Do you want to handle your pet? (1. YES, 2. NO)\0"


TrueP1:
	.ascii "You should get a hamster!\n\0"

TrueP2:
	.ascii "You should get a dog!\n\0"

FalseP1:
	.ascii "You should get a fish!\n\0"

FalseP2:
	.ascii "You should get a cat!\n\0"


.text 
.global Main

Main:
	lea rdx, Prompt
	call PrintString
	jmp QuestionOne

QuestionOne: # Ask if user wants affectionate pet
	lea rdx, Question1
	call PrintString
	call ScanInteger
	cmp rdx, 1
	je QuestionTwo
	cmp rdx, 2
	je QuestionThree
	jmp QuestionOne

QuestionTwo: #Ask user if they want to bring pet on trips 
	lea rdx, Question2
	call PrintString
	call ScanInteger
	cmp rdx, 1
	je TrueTwo
	cmp rdx, 2
	je FalseTwo
	jmp QuestionTwo

QuestionThree: # Ask user if they want to handle pet
	lea rdx, Question3
	call PrintString
	call ScanInteger
	cmp rdx, 1
	je TrueOne
	cmp rdx, 2
	je FalseOne
	jmp QuestionThree

TrueOne: #Get hampster
	lea rdx, TrueP1
	call PrintString
	jmp END

FalseOne: # get fish
	lea rdx, FalseP1
	call PrintString
	jmp END

TrueTwo: # Get dog
	lea rdx, TrueP2
	call PrintString
	jmp END

FalseTwo: # get cat
	lea rdx, FalseP2
	call PrintString
	jmp END


END:
	call EndProgram
