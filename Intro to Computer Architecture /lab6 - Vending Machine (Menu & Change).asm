

.intel_syntax noprefix
.data


Talk:
	.ascii "Hello\n\0"
Greeting:
	.ascii "Fluff-a-matic Vending Machine.\n\0"
GoodBye:
	.ascii "Thank you for using the Fluff-a-matic Vending Machine. Please come again!\n\0"
Cents:
	.ascii "How many cents were entered: \0"

CatNip:
	.ascii "1. Cat Nip (85 cents)\n\0"

String:
	.ascii "2. String (25 cents)\n\0"

Bouncy:
	.ascii "3. Bouncy Ball (60 cents)\n\0"

CatSnack:
	.ascii "4. Cat Snacks (42 cents)\n\0"

NewLine:
	.ascii "\n\0"
Selection:
	.ascii "Enter your selection: \0"
NotEnough:
	.ascii "You did not enter enough change, dispencing change.\n\0"

Dispensing:
	.ascii "\nDispensing: \0"
QuartersLeft:
	.ascii " Quarter(s), \0"
DimesLeft:
	.ascii " Dime(s), \0"
NicklesLeft:
	.ascii " Nickle(s), \0"
PenniesLeft:
	.ascii " Pennie(s)\n\0"

Item:
	.quad CatNip
	.quad String
	.quad Bouncy
	.quad CatSnack

Costs:
	.quad 85
	.quad 25
	.quad 60
	.quad 42

Quarters:
	.quad 0
# 10
Dimes:
	.quad 0

# 5
Nickles:
	.quad 0
Pennies:
	.quad 0




# moves number of dimes into rdx
# mov rdx, [NumberOfDimes]

.text 
.global Main

Main:
	lea rdx, Greeting
	call PrintString
	lea rdx, NewLine
	call PrintString

	# Printing the vending machine list items
	lea rdx, CatNip
	call PrintString
	lea rdx, String
	call PrintString
	lea rdx, Bouncy
	call PrintString
	lea rdx, CatSnack
	call PrintString
	lea rdx, NewLine
	call PrintString


	# Asks user for how many cents they will enter and stores it in r14
	lea rdx, Cents
	call PrintString
	call ScanInteger
	mov r14, rdx
	call PrintRegisters

	# This will assign 1 to rdi, then it will change the index of 
	#mov rdi, 1
	#movb [Talk + rdi * 2], 33

	lea rdx, Selection
	call PrintString
	# This takes user input and subtracts 1 from it to pass it to the array
	call ScanInteger
	sub rdx, 1
	mov r13, rdx


	#r13 hold the user selection
	#r14 holds money inputed - cost of item
	call PrintRegisters
	# Checks to see if the user put in enough change, if not it jmps to ShortOnChange and ends the program 
	cmp r14, [Costs + rdx * 8]
	jl ShortOnChange


	#Subtracts the cosyt from total change inputed
	movq rcx, [Costs + rdx * 8]
	mov rdx, r14
	sub rdx, rcx
	mov r14, rdx


	# Prints the user selection
	movq rcx, [Item + r13 * 8]
	mov rdx, rcx
	call PrintString

QuarterMath:
	#division part
	# numerator in rax
	mov rax, r14
	cqo
	# denomnator in rbx
	mov rbx, 25
	idiv rbx
	# Remainder willbe in r11
	mov r11, rdx
	# total amount will be in rax
	mov [Quarters], rax

	# output
	lea rdx, Dispensing
	call PrintString
	mov rdx, [Quarters]
	call PrintInteger
	lea rdx, QuartersLeft
	call PrintString
DimeMath:
	mov rax, r11
	cqo
	mov rbx, 10
	idiv rbx
	mov r11, rdx
	mov [Dimes], rax
	mov rdx, [Dimes]
	call PrintInteger
	lea rdx, DimesLeft
	call PrintString

NicklesMath:
	mov rax, r11
	cqo
	mov rbx, 5
	idiv rbx
	mov r11, rdx
	mov [Nickles], rax
	mov rdx, [Nickles]
	call PrintInteger
	lea rdx, NicklesLeft
	call PrintString

PenniesMath:
	mov rdx, r11
	call PrintInteger
	lea rdx, PenniesLeft
	call PrintString
	lea rdx, NewLine
	call PrintString


#	lea rdx, NewLine
#	call PrintString
#	mov rdx, Quarters
#	call PrintInteger

	# Prints the user selection
#	movq rcx, [Item + r13 * 8]
#	mov rdx, rcx
#	call PrintString

	lea rdx, GoodBye
	call PrintString
	call EndProgram

ShortOnChange:
	lea rdx, NotEnough
	call PrintString
	call EndProgram
