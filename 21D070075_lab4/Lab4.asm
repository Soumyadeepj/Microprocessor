ORG 0H
LJMP MAIN
ORG 100H
MAIN:
CALL TAKE_INP
CALL QUANT_ENC
CALL LED_DISP
HERE:SJMP HERE
ORG 130H

delay_10sec:
push 01h
MOV R1,#2
H5: ACALL delay_5sec
DJNZ R1,H5
POP 01h
RET

delay_5sec:
push 01h
MOV R1,#20
H4: ACALL delay_250msec
DJNZ R1,H4
pop 01h
RET

delay_250msec:
push 01h
MOV R1,#250
H3: ACALL delay_1ms
DJNZ R1,H3
pop 01h
RET

delay_1ms:
push 00h
mov r0, #4
h2: acall delay_250us
djnz r0, h2
pop 00h
ret

delay_250us:
push 00h
mov r0, #244
h1: djnz r0, h1
pop 00h
ret

TAKE_INP:
//INPUT1
MOV R0,#60H
MOV P1,#1FH
//configure the pins as input pins
LCALL delay_10sec
CPL P1.4
MOV A,#0H
ORL A,P1
SWAP A
MOV @R0,A
MOV P1,#2FH
CALL delay_10sec
CPL P1.5
MOV A,#0H
ORL A,P1
XCHD A,@R0
MOV A,@R0
SWAP A
MOV @R0,A

//INPUT2
INC R0
MOV P1,#3FH
//configure the pins as input pins
LCALL delay_10sec
CPL P1.4
CPL P1.5
MOV A,#0H
ORL A,P1
SWAP A
MOV @R0,A
MOV P1,#0FH
CALL delay_10sec
MOV A,#0H
ORL A,P1
XCHD A,@R0
MOV A,@R0
SWAP A
MOV @R0,A

//INPUT3
INC R0
MOV P1,#1FH
//configure the pins as input pins
LCALL delay_10sec
CPL P1.4
MOV A,#0H
ORL A,P1
SWAP A
MOV @R0,A
MOV P1,#2FH
LCALL delay_10sec
CPL P1.5
MOV A,#0H
ORL A,P1
XCHD A,@R0
MOV A,@R0
SWAP A
MOV @R0,A

//INPUT4
INC R0
MOV P1,#3FH
//configure the pins as input pins
LCALL delay_10sec
CPL P1.4
CPL P1.5
MOV A,#0H
ORL A,P1
SWAP A
MOV @R0,A
MOV P1,#0FH
LCALL delay_10sec
MOV A,#0H
ORL A,P1
XCHD A,@R0
MOV A,@R0
SWAP A
MOV @R0,A
// FOUR INPUT STORE IN 60-63H LOCATION
RET

QUANT_ENC:
MOV R0,#70H
MOV R1,#60H 

loop1:
MOV A,@R1
CJNE A,#00H,loop2 //compare with 0
MOV @R0,#05H // place 5 if equal to 0
JMP END0

loop2: CLR C
CJNE A,#0AH, subloop2 //compare with 10
MOV @R0,#0FH // place 15 if equal to 10
JMP END0

subloop2:
JNC next
MOV @R0,#05H
JMP END0

next:CLR C
CJNE A,#14H ,subloop3 //compare with 20
MOV @R0,#19H //place 25 if equal to 20
JMP END0

subloop3:
JNC next1
MOV @R0,#0FH
JMP END0

next1:CJNE A,#1EH,subloop4 //compare with 30
MOV @R0,#23H //place 35 if equal to 30
JMP END0

subloop4:
JNC next2
MOV @R0,#19H
JMP END0

next2:
MOV @R0,#23H
JMP END0

END0:
//END OF LOOP1
CJNE R0,#73H,CLIMAX0
CLIMAX0:
INC R1
INC R0
JC loop1
RET

LED_DISP:
MOV R0,#70H
ENCODE_LOOP: MOV P1,#0H
             CJNE @R0,#05H,ENCODE1
             SETB P1.4
			 JMP END1
			 ENCODE1:CJNE @R0,#0FH,ENCODE2
			 SETB P1.5
			 JMP END1
			 ENCODE2:CJNE @R0,#19H,ENCODE3
			 SETB P1.6
			 JMP END1
			 ENCODE3: SETB P1.7
			 JMP END1
END1: LCALL delay_5sec
     CJNE R0,#73H,CLIMAX1
	 CLIMAX1:
     INC R0
     JC ENCODE_LOOP
	 MOV R0,#70H
	 SJMP LED_DISP
	 RET	 
END