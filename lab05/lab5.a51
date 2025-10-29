table:
	DB 89H, 45H, 93H, 27H, 65H ,15H

START:
mov dptr, #table
mov A, #0
movc A, @A+dptr
mov 30H, A

mov A, #1
movc A, @A+dptr
mov 31H, A

mov A, #2
movc A, @A+dptr
mov 32H, A

mov A, #3
movc A, @A+dptr
mov 33H, A

mov A, #4
movc A, @A+dptr
mov 34H, A

mov A, #5
movc A, @A+dptr
mov 35H, A

mov r3, #6
L0:
    mov R2, #5
    mov r1, #30h
    mov r0, #31h
    djnz r3,L1
    
L1:
    clr c
    mov a,  @r1
    subb a, @r0
    jnc  L2
    inc r1
    inc r0
    djnz r2,L1
    jmp L0
    
L2:
    mov a, @r1
    xch a, @r0
    mov @r1, a
    inc r1
    inc r0
    djnz r2,L1
    jmp L0
END