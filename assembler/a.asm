CALL :ДжонУик
:Перестрелка
POP [0+BX] ; Киану 
PUSH 8
POP [1+BX] ; Соня
PUSH [1+BX] ; Соня
PUSH 8
MULT
PUSH 0
JE :0
PUSH 5
POP [1+BX] ; Соня
:0
:1
PUSH 0
PUSH 0
JE :2
PUSH 3
POP [1+BX] ; Соня
JMP :1
:2
PUSH 72
POP AX
RET
:ДжонУик
PUSH 8
POP [0+BX] ; Галя
PUSH [0+BX] ; Галя
PUSH 5
PUSH 1
PUSH BX
ADD
POP BX
CALL :Перестрелка
PUSH BX
PUSH 1
SUB
POP BX
PUSH AX
MULT
PUSH AX
OUT_D
POP AX
RET
