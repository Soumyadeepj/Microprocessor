ORG 0H
LJMP MAIN
ORG 100H
MAIN:
CALL QUANT
HERE: SJMP HERE
ORG 130H

QUANT:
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
CJNE R0,#77H,CLIMAX
CLIMAX:
INC R1
INC R0
JC loop1

RET
END




