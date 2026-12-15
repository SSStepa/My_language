CALL :ДжонУик
HLT
:показать
OUT_D
PUSH 1
RET
:смотримВКорень
SQRT
POP AX
RET
:Перестрелка
POP [0+BX] ; Петя 
PUSH 0
POP [1+BX] ; Ваня
PUSH [0+BX] ; Петя
PUSH 0
JE :0
PUSH [0+BX] ; Петя
PUSH 1
SUB
PUSH 0
JE :1
PUSH [0+BX] ; Петя
PUSH 1
SUB
PUSH 3
PUSH BX
ADD
POP BX
CALL :Перестрелка
PUSH BX
PUSH 3
SUB
POP BX
PUSH AX
POP [2+BX] ; Соня
PUSH [0+BX] ; Петя
PUSH 2
SUB
PUSH 4
PUSH BX
ADD
POP BX
CALL :Перестрелка
PUSH BX
PUSH 4
SUB
POP BX
PUSH AX
POP [3+BX] ; Степа
PUSH [2+BX] ; Соня
PUSH [3+BX] ; Степа
ADD
POP AX
RET
:1
PUSH 1
POP AX
RET
:0
PUSH 0
POP AX
RET
:ДжонУик
PUSH 7
POP [0+BX] ; Киану
PUSH [0+BX] ; Киану
PUSH 2
PUSH BX
ADD
POP BX
CALL :Перестрелка
PUSH BX
PUSH 2
SUB
POP BX
PUSH AX
POP [1+BX] ; Джек
PUSH [1+BX] ; Джек
PUSH 2
PUSH BX
ADD
POP BX
CALL :показать
PUSH BX
PUSH 2
SUB
POP BX
PUSH AX
POP AX
PUSH [1+BX] ; Джек
POP AX
RET
