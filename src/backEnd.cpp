#include "../include/backEnd.h"
#include <windows.h>

int main(int argc, char *const *argv)
{
    SetConsoleCP(1251);       
    SetConsoleOutputCP(1251); 

    InitLogDir();

    const char *inFileName  = "../../tree.txt";
    const char *outFileName = "../../a.asm";
    FlagsParse(argc, argv, &inFileName, &outFileName);
    
    string_t str = {};
    GetFileFull(inFileName, &str);
    binTree_t tree = {};

    if (GetTreeFromStr(&tree.data, &str.str) != OK) printf(RED "problem while getting tree" COLOR_RESET);
    TreeDump(&tree);
    
    FILE *outFile = fopen(outFileName, "w");
    if (!outFile) {
        printf(RED "NO FILE TO OUT" COLOR_RESET);
        return 1;
    }

    CompMyStdio(outFile);

    backInnerData_t data = {};
    InitBackData(&data);
    if (CompNode(tree.data, outFile, &data) != OK) printf(RED "problem while asm" COLOR_RESET);

    fclose(outFile);
    TreeDtor(&tree);
    return 0;
}

errorStatus_e InitBackData(backInnerData_t *data)
{
    assert(data);

    data -> namesTable = (char **) calloc(MAX_VARS_IN_FUNC, sizeof(char *));
    if (!(data -> namesTable)) return $ERR(NOMEM, "NOT ENOUGH MEMORY TO INIT NAMES TABLE");

    return OK;
}

errorStatus_e CompNode(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(outFile);
    assert(data);
    $INFO("starting asm node");

    if (!inNode) return OK;

    switch (IN_TYPE)
    {
    case CONST_T:    return CompConst          (inNode, outFile, data);
    case ID_T:       return CompID             (inNode, outFile, data);
    case RESERVER_T: return AsmFuncList[IN_RES](inNode, outFile, data);
    default:
        return $ERR(WRIN, "UNSUPPORTED NODE TYPE");
    }
}

errorStatus_e CompVar(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(inNode);
    assert(outFile);
    $INFO("starting asm var");
    errorStatus_e statusCode = OK;

    (data -> namesTable)[(data -> offset)] = (L(IN_L) -> val).nodeVal.tokenVal;
    (data -> offset)++;
    RUN_COMMAND(CompNode(IN_L, outFile, data), "PROBLEM WHILE GETTING VAR INIT DATA");

    $INFO("ending asm var");
    return statusCode;
}

errorStatus_e CompID(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(inNode);
    assert(outFile);
    assert(data);
    $INFO("starting asm id");
    errorStatus_e statusCode = OK;

    for (size_t ind = 0; ind < data -> offset; ind++) {
        if (strcmp((data -> namesTable)[ind], IN_ID) == 0) {
            OUT_ASM("PUSH [%zu+BX] ; %s\n", ind, IN_ID);
            return OK;
        }
    }

    $INFO("starting asm id");
    return statusCode;
}

errorStatus_e CompAssignment(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(inNode);
    assert(outFile);
    assert(data);
    $INFO("starting asm assignment");
    errorStatus_e statusCode = OK;

    RUN_COMMAND(CompNode(IN_R, outFile, data), "PROBLEM WHILE GETTING ASSIGN RIGHT PART");

    for (size_t ind = 0; ind < data -> offset; ind++) {
        if (strcmp((data -> namesTable)[ind], ID(IN_L)) == 0) {
            OUT_ASM("POP [%zu+BX] ; %s\n", ind, ID(IN_L));
            return OK;
        }
    }

    $INFO("ending asm assignment");
    return statusCode;
}

errorStatus_e CompDivider(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(inNode);
    assert(outFile);
    assert(data);
    $INFO("starting asm ;");
    errorStatus_e statusCode = OK;

    RUN_COMMAND(CompNode(IN_L, outFile, data), "PROBLEM WITH GETTING ; LEFT PART");
    if (T(IN_L) == RESERVER_T && RES(IN_L) == TOK_CALL) 
        OUT_ASM("POP AX\n"); // ignore output of function and clear stack

    RUN_COMMAND(CompNode(IN_R, outFile, data), "PROBLEM WITH GETTING ; LEFT PART");

    $INFO("ending asm ;");
    return statusCode;
}

errorStatus_e CompBegin(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(inNode);
    assert(outFile);
    assert(data);
    $INFO("starting asm {");
    errorStatus_e statusCode = OK;

    RUN_COMMAND(CompNode(IN_L, outFile, data), "PROBLEM WITH GETTING { LEFT PART");
    RUN_COMMAND(CompNode(IN_R, outFile, data), "PROBLEM WITH GETTING { RIGHT PART");

    $INFO("ending asm }");
    return statusCode;
}

errorStatus_e CompEnd(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(inNode);
    assert(outFile);
    assert(data);
    $INFO("starting asm }");
    $INFO("ending asm }");
    return OK;
}

errorStatus_e CompAdd(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(inNode);
    assert(outFile);
    assert(data);
    $INFO("starting asm add");
    errorStatus_e statusCode = OK;

    RUN_COMMAND(CompNode(IN_L, outFile, data), "PROBLEM WITH GETTING ADD LEFT PART");
    RUN_COMMAND(CompNode(IN_R, outFile, data), "PROBLEM WITH GETTING ADD LEFT PART");

    OUT_ASM("ADD\n");

    $INFO("ending asm add");
    return OK;
}

errorStatus_e CompSub(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(inNode);
    assert(outFile);
    assert(data);
    $INFO("starting asm sub");
    errorStatus_e statusCode = OK;

    RUN_COMMAND(CompNode(IN_L, outFile, data), "PROBLEM WITH GETTING ADD LEFT PART");
    RUN_COMMAND(CompNode(IN_R, outFile, data), "PROBLEM WITH GETTING ADD LEFT PART");

    OUT_ASM("SUB\n");

    $INFO("ending asm sub");
    return OK;
}

errorStatus_e CompMult(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(inNode);
    assert(outFile);
    assert(data);
    $INFO("starting asm mult");
    errorStatus_e statusCode = OK;

    RUN_COMMAND(CompNode(IN_L, outFile, data), "PROBLEM WITH GETTING ADD LEFT PART");
    RUN_COMMAND(CompNode(IN_R, outFile, data), "PROBLEM WITH GETTING ADD LEFT PART");

    OUT_ASM("MULT\n");

    $INFO("ending asm mult");
    return OK;
}

errorStatus_e CompDiv(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(inNode);
    assert(outFile);
    assert(data);
    $INFO("starting asm div");
    errorStatus_e statusCode = OK;

    RUN_COMMAND(CompNode(IN_L, outFile, data), "PROBLEM WITH GETTING ADD LEFT PART");
    RUN_COMMAND(CompNode(IN_R, outFile, data), "PROBLEM WITH GETTING ADD LEFT PART");

    OUT_ASM("DIV\n");

    $INFO("ending asm div");
    return OK;
}

errorStatus_e CompConst(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(inNode);
    assert(outFile);
    assert(data);
    $INFO("starting asm const");
        
    OUT_ASM("PUSH %lg\n", IN_CONST);

    $INFO("ending asm const");
    return OK;
}

errorStatus_e CompIf(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(inNode);
    assert(outFile);
    assert(data);
    $INFO("starting asm if");
    errorStatus_e statusCode = OK;

    RUN_COMMAND(CompNode(IN_L, outFile, data), "PROBLEM WHILE GETTING IF STATEMENT");

    size_t place = (data -> jmpInd)++;

    OUT_ASM("PUSH 0\n");
    OUT_ASM("JE :%zu\n", place);
    RUN_COMMAND(CompNode(IN_R, outFile, data), "PROBLEM WHILE GETTING IF STATEMENT");

    OUT_ASM(":%zu\n", place);

    $INFO("ending asm if");
    return statusCode;
}

errorStatus_e CompWhile(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(inNode);
    assert(outFile);
    assert(data);
    $INFO("starting asm While");
    errorStatus_e statusCode = OK;

    size_t start = (data -> jmpInd)++;
    OUT_ASM(":%zu\n", start);
    RUN_COMMAND(CompNode(IN_L, outFile, data), "PROBLEM WHILE GETTING IF STATEMENT");

    size_t place = (data -> jmpInd)++;

    OUT_ASM("PUSH 0\n");
    OUT_ASM("JE :%zu\n", place);
    RUN_COMMAND(CompNode(IN_R, outFile, data), "PROBLEM WHILE GETTING IF STATEMENT");

    OUT_ASM("JMP :%zu\n", start);
    OUT_ASM(":%zu\n", place);

    $INFO("ending asm While");
    return statusCode;
}

errorStatus_e CompCall(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(inNode);
    assert(outFile);
    assert(data);
    $INFO("starting asm fuction call");
    errorStatus_e statusCode = OK;

    RUN_COMMAND(CompCallArg(IN_R, outFile, data), "PROBLEM WHILE GETTING ARGS");

    OUT_ASM("PUSH %zu\n", data -> offset);
    OUT_ASM("PUSH BX\n");
    OUT_ASM("ADD\n");
    OUT_ASM("POP BX\n"); // PUSH POP BX

    size_t oldOffset = data -> offset;
    char **oldTable = data -> namesTable;
    data -> namesTable = (char **) calloc(MAX_VARS_IN_FUNC, sizeof(char *));
    if (!(data -> namesTable)) return $ERR(NOMEM, "NOT ENOUGH MEMORY TO INIT NAMES TABLE");

    OUT_ASM("CALL :%s\n", ID(IN_L));

    data -> offset = oldOffset;
    free(data -> namesTable);
    data -> namesTable = oldTable;

    OUT_ASM("PUSH BX\n");
    OUT_ASM("PUSH %zu\n", data -> offset);
    OUT_ASM("SUB\n");
    OUT_ASM("POP BX\n");

    OUT_ASM("PUSH AX\n");

    $INFO("ending asm fuction call");
    return statusCode;
}

errorStatus_e CompCallArg(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(outFile);
    assert(data);
    $INFO("starting asm fuction call args");
    errorStatus_e statusCode = OK;

    if (!inNode) return statusCode;

    if (IN_TYPE == RESERVER_T && IN_RES == TOK_COMMA) {
        RUN_COMMAND(CompNode   (IN_L, outFile, data), "PROBLEM WHILE ADDING ARG");
        RUN_COMMAND(CompCallArg(IN_R, outFile, data), "PROBLEM WHILE ADDING NEXT");
    } else {
        RUN_COMMAND(CompNode(inNode, outFile, data), "PROBLEM WHILE ADDING ARG");
    }

    $INFO("starting asm fuction call args");
    return statusCode;
}

errorStatus_e CompFunction(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(inNode);
    assert(outFile);
    assert(data);
    $INFO("starting asm fuction def");
    errorStatus_e statusCode = OK;

    OUT_ASM(":%s\n", ID(IN_L));
    data -> offset = 0;

    RUN_COMMAND(CompFunctionArgs(L(IN_L), outFile, data), "PROBLEM WHILE GETTING ARGS FOR FUNC");
    for (size_t i = data -> offset; i > 0; i--)
        OUT_ASM("POP [%zu+BX] ; %s \n", i - 1, (data -> namesTable)[i - 1]);

    RUN_COMMAND(CompNode(R(IN_L), outFile, data), "PROBLEM WHILE GETTING FUNCTION BODY");

    RUN_COMMAND(CompNode(IN_R, outFile, data), "PROBLEM WHILE PARSING NEXT FUNC");

    $INFO("ending asm fuction def");
    return statusCode;
}

errorStatus_e CompFunctionArgs(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(outFile);
    $INFO("starting asm func arg");
    errorStatus_e statusCode = OK;

    if (!inNode) return statusCode;

    (data -> namesTable)[(data -> offset)] = (IN_L -> val).nodeVal.tokenVal;
    (data -> offset)++;
    RUN_COMMAND(CompFunctionArgs(IN_R, outFile, data), "PROBLEM WHILE GETTING VAR INIT DATA");

    $INFO("ending asm func arg");
    return statusCode;
}

errorStatus_e CompFunctionRet(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data)
{
    assert(inNode);
    assert(outFile);
    assert(data);
    $INFO("starting asm fuction ret");
    errorStatus_e statusCode = OK;
    
    RUN_COMMAND(CompNode(IN_L, outFile, data), "PROBLEM WHILE PARSING RET");
    OUT_ASM("POP AX\n");
    OUT_ASM("RET\n");

    $INFO("ending asm fuction ret");
    return statusCode;
}

errorStatus_e CompMyStdio(FILE *outFile)
{
    assert(outFile);
    $INFO("starting asm stdio");

    OUT_ASM("CALL :%s\n", MAIN_FUNCTION_NAME);
    OUT_ASM("HLT\n");

    OUT_ASM(":показать\n");
    OUT_ASM("OUT_D\n");
    OUT_ASM("PUSH 1\n");
    OUT_ASM("RET\n");

    OUT_ASM(":смотрим¬ орень\n");
    OUT_ASM("SQRT\n");
    OUT_ASM("POP AX\n");
    OUT_ASM("RET\n");

    $INFO("starting asm stdio");
    return OK;
}
