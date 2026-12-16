#include "../include/scanner.h"
#include "../include/recDown.h"
#include "../include/basic.h"
#include <windows.h>

// предлоги как пустые 
// подежи для 2/3

int main(int argc, char *const *argv)
{
    SetConsoleCP(1251);       
    SetConsoleOutputCP(1251); 

    InitLogDir();

    const char *inFileName  = "../../in.txt";
    const char *outFileName = "../../tree.txt";
    FlagsParse(argc, argv, &inFileName, &outFileName);

    tokenList_t tokensList = {};
    string_t str = {};

    Scanner(inFileName, &tokensList, &str);

    binTree_t tree = {};
    innerData_t data = {};

    GetGrammar(&tokensList, &(tree.data), str.str, &data);
    if (CheckIfIsMain(&data) != OK) {
        printf(RED "No main function in your file!\n" COLOR_RESET);
        return 1;
    }

    FILE *outFile = fopen(outFileName, "w");
    if (!outFile) {
        printf(RED "NO FILE TO OUT" COLOR_RESET);
        return 1;
    }

    TreeDump(&tree);
    OutTreeIntoFile(tree.data, outFile, data.namesTable.namesTable);

    free(tokensList.tokensList);
    free(str.str);
    fclose(outFile);

    return 0;
}

