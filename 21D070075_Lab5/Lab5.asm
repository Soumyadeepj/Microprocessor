ORG 0H
LJMP MAIN
ORG 100H
MAIN:
CALL TAKE_INP
CALL CHECK_INP
CALL SOUND
LJMP MAIN
ORG 130H

delay_255hz:
push 00h
mov r0, #4  // 7 or 8  3.9215
h2: acall delay_500us
djnz r0, h2
pop 00h
ret

delay_290hz:
push 00h
mov r0, #3  // 6 or 7   3.4482
h3: acall delay_500us
djnz r0,h3
acall delay_250us
pop 00h
ret

delay_325hz:
push 00h
mov r0, #3   // 5 or 6  3.0769
h4: acall delay_500us
djnz r0,h4
acall delay_50us
pop 00h
ret

delay_345hz:
push 00h
mov r0,#3   // 5 or 6 2.8985
h5: acall delay_500us1
djnz r0,h5
pop 00h
ret

delay_500us:
push 00h
mov r0,#2
h6: acall delay_250us
djnz r0, h6
pop 00h
ret

delay_500us1:
push 00h
mov r0,#2
h8: acall delay_250us1
djnz r0, h8
pop 00h
ret

delay_250us1:
push 00h
mov r0,#227
h9: djnz r0, h9
pop 00h
ret

delay_50us:
push 00h
mov r0,#56
h7: djnz r0, h7
pop 00h
ret

delay_250us:
push 00h
mov r0,#235
h1: djnz r0, h1
pop 00h
ret


TAKE_INP:

//MOV P1, #0Fh
MOV R2, P1
ANL 02h, #0Fh

CHECK_INP:
MOV R3, #01h
MOV R4, #03h
MOV R5, #07h
MOV R6, #0Fh
MOV R7, #04
MOV R0, #03h
loop:
MOV A, R2
CLR C
SUBB A, @R0
JZ MR1
INC R0
djnz R7, loop
MR1:
MOV A, @R0
MOV R1, A
RET

SOUND:
MOV R2, #01
MOV R3, #02
MOV R4, #03
MOV R5, #04

MOV A, R7
CLR C
SUBB A, R5
JZ PLAY_SA

MOV A, R7
CLR C
SUBB A, R4
JZ PLAY_RE

MOV A, R7
CLR C
SUBB A, R3
JZ PLAY_GA

MOV A, R7
CLR C
SUBB A, R2
JZ PLAY_MA

PLAY_SA:
CPL P0.7
LCALL delay_255hz
CPL P0.7
LCALL delay_255hz
LJMP CHECKSWITCH

PLAY_RE:
CPL P0.7
LCALL delay_290hz
CPL P0.7
LCALL delay_290hz
LJMP CHECKSWITCH

PLAY_GA:
CPL P0.7
LCALL delay_325hz
CPL P0.7
LCALL delay_325hz
LJMP CHECKSWITCH

PLAY_MA:
CPL P0.7
LCALL delay_345hz
CPL P0.7
LCALL delay_345hz
LJMP CHECKSWITCH

CHECKSWITCH:
RET
END