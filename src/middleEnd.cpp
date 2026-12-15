#include "../include/middleEnd.h"
#include <windows.h>

int main(int argc, char *const *argv)
{
    SetConsoleCP(1251);       
    SetConsoleOutputCP(1251); 
    InitLogDir();

    const char *inFileName  = "../../tree.txt";
    const char *outFileName = "../../tree.txt";
    FlagsParse(argc, argv, &inFileName, &outFileName);
    
    string_t str = {};
    GetFileFull(inFileName, &str);
    binTree_t tree = {};

    if (GetTreeFromStr(&tree.data, &str.str) != OK) printf(RED "problem while getting tree" COLOR_RESET);

    if (OptimizeTree(&tree) != OK) printf(RED "problem while init" COLOR_RESET);
    // TreeDump(&tree);
    
    FILE *outFile = fopen(outFileName, "w");
    if (!outFile) {
        printf(RED "NO FILE TO OUT" COLOR_RESET);
        return 1;
    }

    nameInfo_t data = {};
    OutTreeIntoFile(tree.data, outFile, &data);
    fclose(outFile);
    str.str -= str.len;
    free(str.str);
    TreeDtor(&tree);
    return 0;
}

errorStatus_e OptimizeTree(binTree_t *tree)
{
    assert(tree);
    errorStatus_e statusCode = OK;

    bool isChanged = false;

    do {
        isChanged = false;
        RUN_COMMAND(ConstFold(tree -> data, &isChanged), "PROBLEM WHILE CONDS FOLD");
        RUN_COMMAND(AlgebraSimpl(&(tree -> data), &isChanged), "PROBLEM WHILE ALGEBRA SIMPLIFICATION");
    } while (isChanged);

    return statusCode;
}

errorStatus_e ConstFold(binTreeNode_t *inNode, bool *isChanged)
{
    assert(isChanged);

    if (!inNode) return OK;
    if (IN_TYPE == CONST_T || IN_TYPE == VAR_T) return OK;

    if (ConstFold(IN_L, isChanged) != OK) return WRIN;
    if (ConstFold(IN_R, isChanged) != OK) return WRIN;

    if (IN_TYPE == RESERVER_T && IN_L && IN_R && T(IN_L) == CONST_T && T(IN_R) == CONST_T) {
        switch (IN_RES)
        {
        case TOK_ADD:
            IN_CONST = C(IN_L) + C(IN_R);
            break;
        case TOK_SUB:
            IN_CONST = C(IN_L) - C(IN_R);
            break;
        case TOK_MULT:
            IN_CONST = C(IN_L) * C(IN_R);
            break;
        case TOK_DIV:
            if (IsZero(C(IN_R))) return $ERR(WRIN, "DIVISION BY ZERO");
            IN_CONST = C(IN_L) / C(IN_R);
            break;
        default:
            return OK;
        }
        TreeNodeDelete(&IN_L);
        TreeNodeDelete(&IN_R);
        IN_TYPE = CONST_T;
        *isChanged = true;
    }

    return OK;
}

errorStatus_e AlgebraSimpl(binTreeNode_t **node, bool *isChanged)
{
    assert(node);
    assert(isChanged);

    binTreeNode_t *inNode = *node;
    errorStatus_e statusCode = OK;
    binTreeNodeVal_t val = {};

    if (!inNode) return OK;
    if (IN_TYPE == CONST_T || IN_TYPE == VAR_T) return OK;

    RUN_COMMAND(AlgebraSimpl(&IN_L, isChanged), "PROBLEM WHILE CHECKING LEFT SUBTREE"); 
    RUN_COMMAND(AlgebraSimpl(&IN_R, isChanged), "PROBLEM WHILE CHECKING RIGHT SUBTREE");

    if (!IN_R || !IN_L) return OK;

    switch (IN_RES)
    {
        case TOK_ADD:
            if      (IS_CONST(T(IN_L)) && IsZero(C(IN_L))) {RelocateNode(node, IN_L, IN_R); *isChanged = true;}
            else if (IS_CONST(T(IN_R)) && IsZero(C(IN_R))) {RelocateNode(node, IN_R, IN_L); *isChanged = true;}
            return OK;
        case TOK_SUB:
            if      (IS_CONST(T(IN_R)) && IsZero(C(IN_R))) {RelocateNode(node, IN_R, IN_L); *isChanged = true;}
            return OK;
        case  TOK_MULT:
            if      (IS_CONST(T(IN_L)) && IsZero(C(IN_L)))     {REPLACE_WITH(0); *isChanged = true;}
            else if (IS_CONST(T(IN_R)) && IsZero(C(IN_R)))     {REPLACE_WITH(0); *isChanged = true;}
            else if (IS_CONST(T(IN_L)) && IsZero(C(IN_L) - 1)) {RelocateNode(node, IN_L, IN_R); *isChanged = true;}
            else if (IS_CONST(T(IN_R)) && IsZero(C(IN_R) - 1)) {RelocateNode(node, IN_R, IN_L); *isChanged = true;}
            return OK;
        case TOK_DIV:
            if      (IS_CONST(T(IN_L)) && IsZero(C(IN_L)))                          {REPLACE_WITH(0); *isChanged = true;}
            else if (IS_CONST(T(IN_R)) && IsZero(C(IN_R) - 1))                      {RelocateNode(node, IN_R, IN_L); *isChanged = true;}
            return OK;
        default:
            return OK;
    }
}

errorStatus_e RelocateNode(binTreeNode_t **node, binTreeNode_t *delNode, binTreeNode_t *reconNode)
{
    assert(node);
    assert(delNode);
    assert(reconNode);

    TreeNodeDelete(&delNode);
    free(*node);
    *node = reconNode;

    return OK;
}
