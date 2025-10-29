TEXT:
	DB 89H,45H,93H,27H,67H,15H
		
START:
	MOV DPTR,#TEXT
	MOV A, #0
	MOVC A, @a+dptr
	mov 30h, a
	mov a, #1
	movc a, @a+dptr
	mov 31h, a
	mov a, #2
	movc a, @a+dptr
	mov 32h, a
	mov a, #3
	movc a, @a+dptr
	mov 33h, a
	MOV A, #4
	MOVC A, @a+dptr
	mov 34h, a
	MOV A, #5
	MOVC A, @a+dptr
	mov 35h, a
	
	
	
	

MOV A, 30H
ADD A,32H
MOV 40H,A
MOV A,31H
ADDC A,33H
MOV 41H,A

MOV A, 30H
SUBB A,32H
MOV 42H,A
MOV A,31H
SUBB A,33H
MOV 43H,A

MOV A, 30h
MOV B, 32h
MUL AB
MOV 44H,A
MOV 50H,B
MOV A, 31h
MOV B, 32h
MUL AB
MOV 46H,b
ADD A, 50H
MOV 45H,A


MOV A, 34H
MOV B, 35H
DIV AB
MOV 48H, A
MOV 47H,B

END