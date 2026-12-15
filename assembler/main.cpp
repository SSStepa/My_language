#include "assembler.h"
#include <windows.h>

int main(const int argc, char *const *argv)
{
    SetConsoleCP(1251);       
    SetConsoleOutputCP(1251); 
    SetUpLog();

    const char *inFileName = "./assembler/a.asm";
    const char *outFileName = "./a.bin";

    FlagsParse(argc, argv, &inFileName, &outFileName);
    
    Assembler(inFileName, outFileName, "./assembler/b.txt");

    return 0;
}