#include "../include/scanner.h"
#include "../include/recDown.h"
#include "../include/basic.h"
#include <windows.h>

int main()
{
    SetConsoleCP(1251);       
    SetConsoleOutputCP(1251); 

    InitLogDir();

    tokenList_t tokensList = {};
    const char *inFile = "../../in.txt";
    string_t str = {};

    Scanner(inFile, &tokensList, &str);

    binTree_t tree = {};
    innerData_t data = {};

    GetGrammar(&tokensList, &(tree.data), str.str, &data);

    FILE *outFile = fopen("../../tree.txt", "w");
    if (!outFile) {
        printf(RED "NO FILE TO OUT" COLOR_RESET);
        fflush(stdout);
        return 1;
    }

    OutTreeIntoFile(tree.data, outFile, data.namesTable.namesTable);
    free(str.str);

    fclose(outFile);

    GetFileFull("../../tree.txt", &str);

    if (GetTreeFromStr(&tree.data, &str.str) != OK) printf(RED "PROBLEM" COLOR_RESET);
    TreeDump(&tree);

    free(tokensList.tokensList);
    return 0;
}

