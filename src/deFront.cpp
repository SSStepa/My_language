#include "../include/deFront.h"
#include <windows.h>

int main(int argc, char *const *argv)
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    InitLogDir();

    const char *inFileName  = "../../tree.txt";
    const char *outFileName = "../../decomp.txt";
    FlagsParse(argc, argv, &inFileName, &outFileName);

    string_t str = {};
    GetFileFull(inFileName, &str);

    binTree_t tree = {};
    char *strPtr = str.str;

    if (GetTreeFromStr(&tree.data, &strPtr) != OK) {
        printf(RED "problem while getting tree\n" COLOR_RESET);
        free(str.str);
        return 1;
    }

    TreeDump(&tree);

    outData_t data = {};
    data.outFile = fopen(outFileName, "w");
    if (!data.outFile) {
        printf(RED "NO FILE TO OUT\n" COLOR_RESET);
        free(str.str);
        return 1;
    }

    errorStatus_e status = DeNode(tree.data, &data);

    fclose(data.outFile);
    TreeDtor(&tree);
    free(str.str);
    return (status == OK) ? 0 : 1;
}

errorStatus_e DeNode(binTreeNode_t *inNode, outData_t *data)
{
    assert(data);
    $INFO("starting decoding node");

    if (!inNode) return OK;

    errorStatus_e statusCode = OK;

    switch (IN_TYPE)
    {
    case CONST_T:    return DeConst                   (inNode, data);
    case ID_T:       return DeVar                     (inNode, data);
    case RESERVER_T: return DE_RESERVED_FUNCS[IN_RES] (inNode, data);
    default:
        return $ERR(WRIN, "UNSUPPORTED NODE TYPE");
    }
}

errorStatus_e DeConst(binTreeNode_t *inNode, outData_t *data)
{
    assert(inNode);
    assert(data);
    $INFO("starting decoding const");

    WR_CODE("%lg", IN_CONST);

    $INFO("ending decoding const");
    return OK;
}

errorStatus_e DeVar(binTreeNode_t *inNode, outData_t *data)
{
    assert(inNode);
    assert(data);
    $INFO("starting decoding var");

    WR_CODE("%s", IN_ID);

    $INFO("ending decoding var");
    return OK;
}

errorStatus_e DeUnOpp(binTreeNode_t *inNode, outData_t *data)
{
    assert(inNode);
    assert(data);
    $INFO("starting decoding unary op");
    errorStatus_e statusCode = OK;

    WR_CODE("%s ", RESERVED_WORDS[IN_RES].name);

    RUN_COMMAND(DeNode(IN_L, data), "PROBLEM WHILE OUTING UNARY LEFT");
    RUN_COMMAND(DeNode(IN_R, data), "PROBLEM WHILE OUTING UNARY RIGHT");

    $INFO("ending decoding unary op");
    return statusCode;
}

errorStatus_e DeAssign(binTreeNode_t *inNode, outData_t *data)
{
    assert(inNode);
    assert(data);
    $INFO("starting decoding assign");
    errorStatus_e statusCode = OK;

    RUN_COMMAND(DeNode(IN_L, data), "PROBLEM WHILE OUTING ASSIGN LEFT");
    WR_CODE(" %s ", RESERVED_WORDS[IN_RES].name);
    RUN_COMMAND(DeNode(IN_R, data), "PROBLEM WHILE OUTING ASSIGN RIGHT");

    $INFO("ending decoding assign");
    return statusCode;
}

errorStatus_e DeInOpp(binTreeNode_t *inNode, outData_t *data)
{
    assert(inNode);
    assert(data);
    $INFO("starting decoding binary op");
    errorStatus_e statusCode = OK;

    int inPrio   = GetOpPriority(IN_RES);
    int lPrio  = GetNodePriority(IN_L);
    int rPrio = GetNodePriority(IN_R);

    bool lPar  = (lPrio < inPrio);
    bool rPar = (rPrio < inPrio) || (rPrio == inPrio && (IN_RES == TOK_SUB || IN_RES == TOK_DIV));

    if (lPar) WR_CODE("%s", RESERVED_WORDS[TOK_LPAR].name);
    RUN_COMMAND(DeNode(IN_L, data), "PROBLEM WHILE OUTING LEFT OP");
    if (lPar) WR_CODE("%s", RESERVED_WORDS[TOK_RPAR].name);

    WR_CODE(" %s ", RESERVED_WORDS[IN_RES].name);

    if (rPar) WR_CODE("%s", RESERVED_WORDS[TOK_LPAR].name);
    RUN_COMMAND(DeNode(IN_R, data), "PROBLEM WHILE OUTING RIGHT OP");
    if (rPar) WR_CODE("%s", RESERVED_WORDS[TOK_RPAR].name);

    $INFO("ending decoding binary op");
    return statusCode;
}

errorStatus_e DeComma(binTreeNode_t *inNode, outData_t *data)
{
    assert(inNode);
    assert(data);
    $INFO("starting decoding comma");
    errorStatus_e statusCode = OK;

    RUN_COMMAND(DeNode(IN_L, data), "PROBLEM WHILE OUTING COMMA LEFT");
    WR_CODE("%s ", RESERVED_WORDS[IN_RES].name);
    RUN_COMMAND(DeNode(IN_R, data), "PROBLEM WHILE OUTING COMMA RIGHT");

    $INFO("ending decoding comma");
    return statusCode;
}

errorStatus_e DeFunc(binTreeNode_t *inNode, outData_t *data)
{
    assert(inNode);
    assert(data);
    $INFO("starting decoding func");
    errorStatus_e statusCode = OK;

    WR_CODE("%s ", RESERVED_WORDS[IN_RES].name);
    RUN_COMMAND(DeNode(IN_L, data), "PROBLEM WHILE OUTING FUNC NAME");

    WR_CODE(" %s", RESERVED_WORDS[TOK_LPAR].name);
    RUN_COMMAND(DeNode(L(IN_L), data), "PROBLEM WHILE OUTING FUNC ARGS");
    WR_CODE("%s\n", RESERVED_WORDS[TOK_RPAR].name);

    WR_CODE("%s\n", RESERVED_WORDS[TOK_BEGIN].name);
    (data -> tabs)++;
    PrintTabs(data);

    RUN_COMMAND(DeNode(R(IN_L), data), "PROBLEM WHILE OUTING FUNC BODY");
    (data -> tabs)--;
    WR_CODE("%s\n", RESERVED_WORDS[TOK_END].name);

    WR_CODE("\n");
    RUN_COMMAND(DeNode(IN_R, data), "PROBLEM WHILE OUTING FUNC NEXT");

    $INFO("ending decoding func");
    return statusCode;
}

errorStatus_e DePreOpp(binTreeNode_t *inNode, outData_t *data)
{
    assert(inNode);
    assert(data);
    $INFO("starting decoding pre op");
    errorStatus_e statusCode = OK;

    WR_CODE("%s %s", RESERVED_WORDS[IN_RES].name, RESERVED_WORDS[TOK_LPAR].name);
    RUN_COMMAND(DeNode(IN_L, data), "PROBLEM WHILE OUTING OP E");
    WR_CODE("%s\n", RESERVED_WORDS[TOK_RPAR].name);
    RUN_COMMAND(DeNode(IN_R, data), "PROBLEM WHILE OUTING OP BLK");

    $INFO("ending decoding pre op");
    return statusCode;
}

errorStatus_e DeCall(binTreeNode_t *inNode, outData_t *data)
{
    assert(inNode);
    assert(data);
    $INFO("starting decoding call");
    errorStatus_e statusCode = OK;

    WR_CODE("%s ", RESERVED_WORDS[IN_RES].name);
    RUN_COMMAND(DeNode(IN_L, data), "PROBLEM WHILE OUTING CALL NAME");
    WR_CODE(" %s", RESERVED_WORDS[TOK_LPAR].name);
    RUN_COMMAND(DeNode(IN_R, data), "PROBLEM WHILE OUTING CALL ARGS");
    WR_CODE("%s", RESERVED_WORDS[TOK_RPAR].name);

    $INFO("ending decoding call");
    return statusCode;
}

bool IsBlockNode(binTreeNode_t *inNode)
{
    if (!inNode || IN_TYPE != RESERVER_T)
        return false;

    return (IN_RES == TOK_IF || IN_RES == TOK_WHILE || IN_RES == TOK_BEGIN);
}

errorStatus_e DeBegin(binTreeNode_t *inNode, outData_t *data)
{
    assert(inNode);
    assert(data);
    $INFO("starting decoding begin");
    errorStatus_e statusCode = OK;

    PrintTabs(data);
    WR_CODE("%s\n", RESERVED_WORDS[IN_RES].name);

    (data->tabs)++;
    if (IN_L) {
        PrintTabs(data);
        RUN_COMMAND(DeNode(IN_L, data), "PROBLEM WHILE OUTING BEGIN BODY");
    }
    (data->tabs)--;

    WR_CODE("%s", RESERVED_WORDS[TOK_END].name);

    if (IN_R) {
        WR_CODE("\n");
        PrintTabs(data);
        RUN_COMMAND(DeNode(IN_R, data), "PROBLEM WHILE OUTING BEGIN AFTER");
    }

    $INFO("ending decoding begin");
    return statusCode;
}

errorStatus_e DeEnd(binTreeNode_t *inNode, outData_t *data)
{
    assert(inNode);
    assert(data);
    $INFO("starting decoding end");
    $INFO("ending decoding end");
    return OK;
}

errorStatus_e DeDivider(binTreeNode_t *inNode, outData_t *data)
{
    assert(inNode);
    assert(data);
    $INFO("starting decoding divider");
    errorStatus_e statusCode = OK;

    RUN_COMMAND(DeNode(IN_L, data), "PROBLEM WHILE OUTING LEFT DIVIDER");

    if (IsBlockNode(IN_L))
        WR_CODE("\n");
    else
        WR_CODE("%s\n", RESERVED_WORDS[IN_RES].name);

    if (IN_R) {
        PrintTabs(data);
        RUN_COMMAND(DeNode(IN_R, data), "PROBLEM WHILE OUTING RIGHT DIVIDER");
    }

    $INFO("ending decoding divider");
    return statusCode;
}

void PrintTabs(outData_t *data)
{
    assert(data);
    for (size_t i = 0; i < data -> tabs; i++)
        WR_CODE("    ");
}

int GetOpPriority(reservedWords_e tokType)
{
    switch (tokType)
    {
        case TOK_ASSIGN:              return 1;
        case TOK_ADD:  case TOK_SUB:  return 2;
        case TOK_MULT: case TOK_DIV:  return 3;
        default:                      return 10;
    }
}

int GetNodePriority(binTreeNode_t *inNode)
{
    if (!inNode || IN_TYPE != RESERVER_T)
        return 10;

    return GetOpPriority(IN_RES);
}

