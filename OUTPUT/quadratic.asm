	PUSH 1
	POP [0]                 ; Эдгар
	PUSH 5
	POP [1]                 ; Булл
	PUSH 6
	POP [2]                 ; Шелли
	PUSH [1]                    ; Булл
	PUSH [1]                    ; Булл
	MUL
	PUSH 4
	PUSH [0]                    ; Эдгар
	MUL
	PUSH [2]                    ; Шелли
	MUL
	SUB
	POP [3]                 ; Дэррил
	PUSH [3]                    ; Дэррил
	PUSH 0
	JA label_0

	JUMP label_1

label_0:
	PUSH 0
	PUSH [1]                    ; Булл
	SUB
	PUSH [3]                    ; Дэррил
	SQR
	ADD
	PUSH 2
	PUSH [0]                    ; Эдгар
	MUL
	DIV
	POP [4]                 ; Бонни
	PUSH 0
	PUSH [1]                    ; Булл
	SUB
	PUSH [3]                    ; Дэррил
	SQR
	SUB
	PUSH 2
	PUSH [0]                    ; Эдгар
	MUL
	DIV
	POP [5]                 ; Бо
	PUSH [4]                    ; Бонни
	OUT
	PUSH [5]                    ; Бо
	OUT

label_1:
	PUSH [3]                    ; Дэррил
	PUSH 0
	JE label_2

	JUMP label_3

label_2:
	PUSH 0
	PUSH [1]                    ; Булл
	SUB
	PUSH 2
	PUSH [0]                    ; Эдгар
	MUL
	DIV
	POP [6]                 ; Бонни
	PUSH [6]                    ; Бонни
	OUT

label_3:
	PUSH [3]                    ; Дэррил
	PUSH 0
	JB label_4

	JUMP label_5

label_4:
	PUSH 0
	OUT
	PUSH 0
	RET

label_5:
	HLT
