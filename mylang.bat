.\frontend.exe  -i ../../%1   -o ../../tree.txt
.\middleend.exe -i ../../tree.txt -o ../../tree.txt
.\backend.exe   -i ../../tree.txt -o ../../assembler/a.asm
.\asm.exe
.\proc.exe
