#include "proc.h"

int main(const int argc, char *const *argv)
{
    SetUpLog();
    
    const char *inFileName = "./a.bin";
    const char *outFileName = "";

    FlagsParse(argc, argv, &inFileName, &outFileName);

    Proc(inFileName);

    return 0;
}