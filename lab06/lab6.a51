start:
    mov P0, #0

;----------set p2.6 p2.7 port ------------

SCAN:
    mov A, P2
    CPL A
	;mov A, #00H ;test
	;mov A, #40H ;test
	;mov A, #80H ;test
	;mov A, #0C0H ;test
    
CHK1: ;00 p2.6 off p2.7 off
    cjne A,#00H, CHK2
    call clearRegister
    jmp CHK_END
    
CHK2: ;01 p2.6 on p2.7off
    cjne A, #40H, CHK3
    call LEDcontrol
    jmp CHK_END
    
CHK3: ;10 p2.6 off p2.7on
    cjne A, #80H, CHK4
    call calculate
    jmp CHK_END
    
CHK4: ;11 p2.6 on  p2.7 on
    cjne A, #0C0H, CHK_END
    call Sort
	jmp CHK_END

CHK_END:
    jmp SCAN

;--------require 1 30~37h to 0 -------------


clearRegister:

    mov 30H, #00H
    mov 31H, #00H
    mov 32H, #00H
    mov 33H, #00H
    mov 34H, #00H
    mov 35H, #00H
    mov 36H, #00H
    mov 37H, #00H
ret


;--------require 2 LED control ---------

LEDcontrol:

    mov dptr, #table
    mov a, #0
    movc a, @a+dptr
    mov P0, a
    call delay100ms
    mov 30h, a
	
    mov dptr, #table
    mov a, #1
    movc a, @a+dptr
    mov P0, a
    call delay100ms
    mov 31h, a
	
    mov dptr, #table
    mov a, #2
    movc a, @a+dptr
    mov P0, a
    call delay100ms
    mov 32h, a
	
    mov dptr, #table
    mov a, #3
    movc a, @a+dptr
    mov P0, a
    call delay100ms
    mov 33h, a
	
    mov dptr, #table
    mov a, #4
    movc a, @a+dptr
    mov P0, a
    call delay100ms
    mov 34h, a
	
    mov dptr, #table
    mov a, #5
    movc a, @a+dptr
    mov P0, a
    call delay100ms
    mov 35h, a
	
    mov dptr, #table
    mov a, #6
    movc a, @a+dptr
    mov P0, a
    call delay100ms
    mov 36h, a
	
    mov dptr, #table
    mov a, #7
    movc a, @a+dptr
    mov P0, a
    call delay100ms
    mov 37h, a
	
	
ret

;--------control speed of LED -----------

delay100ms: 
    mov r6,#200
D1:
    mov r5,#248
    djnz r5,$
    djnz r6,D1
ret


table:
    DB 00H, 81H, 0C3H, 0E7H, 0FFH, 07EH, 3CH, 18H
		

;----------require 3 do the simple math question --------


calculate:

    MOV DPTR,#TEXT
    MOV A, #0
    MOVC A, @a+dptr
    mov 20h, a
    
    MOV DPTR,#TEXT
    mov a, #1
    movc a, @a+dptr
    mov 21h, a
    
    MOV DPTR,#TEXT
    mov a, #2
    movc a, @a+dptr
    mov 22h, a
    
    MOV DPTR,#TEXT
    mov a, #3
    movc a, @a+dptr
    mov 23h, a
    
    MOV DPTR,#TEXT
    MOV A, #4
    MOVC A, @a+dptr
    mov 24h, a
    
    MOV DPTR,#TEXT
    MOV A, #5
    MOVC A, @a+dptr
    mov 25h, a
    
    ;addition
    MOV A, 20H
    ADD A,22H
    MOV 30H,A
    MOV A,21H
    ADDC A,23H
    MOV 31H,A

    ;subtraction
    MOV A, 20H
    SUBB A,22H
    MOV 32H,A
    MOV A,21H
    SUBB A,23H
    MOV 33H,A

    ;multiplication
    MOV A, 20h
    MOV B, 22h
    MUL AB
    MOV 34H,A
    MOV 40H,B
    MOV A, 21h
    MOV B, 22h
    MUL AB
    MOV 36H,b
    ADD A, 40H
    MOV 35H,A
    ;divison
    MOV A, 24H
    MOV B, 25H
    DIV AB
    MOV 38H, A
    MOV 37H, B
    
    
ret

text:
    DB 90H, 34H, 86H, 23H, 57H, 12H

;---------- sort the number from small to big -------------


Sort:

    mov dptr, #table2
    mov A, #0
    movc A, @A+dptr
    mov 30H, A
    
    mov dptr, #table2
    mov A, #1
    movc A, @A+dptr
    mov 31H, A
    
    mov dptr, #table2
    mov A, #2
    movc A, @A+dptr
    mov 32H, A
    
    mov dptr, #table2
    mov A, #3
    movc A, @A+dptr
    mov 33H, A
    
    mov dptr, #table2
    mov A, #4
    movc A, @A+dptr
    mov 34H, A
    
    mov dptr, #table2
    mov A, #5
    movc A, @A+dptr
    mov 35H, A
	
	mov dptr, #table2
    mov A, #6
    movc A, @A+dptr
    mov 36H, A
	
	mov dptr, #table2
    mov A, #7
    movc A, @A+dptr
    mov 37H, A
    
    mov r3, #8
    
L0:

    mov R2, #7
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
ret


table2:
    DB 00H, 81H, 0C3H, 0E7H, 0FFH, 07EH, 3CH, 18H
		
end
    