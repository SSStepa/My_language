#include "../include/scanner.h"

errorStatus_e Scanner(const char *inFileName, tokenList_t *inTokensList)
{
    assert(inFileName);
    assert(inTokensList);
    $INFO("starting scaning(lexical analyze)");
    errorStatus_e statusCode = OK;

    string_t inStr      = {};
    size_t tokensAmount =  0;
    RUN_COMMAND(GetDataAndInit(inFileName, inTokensList, &inStr), "PROBLEM WHILE GETTING DATA AND INITING");

    for (size_t ind = 0; ind < inStr.len; ind++) {
        if (tokensAmount == inTokensList -> len) 
            RUN_COMMAND(ReallocTokensList(inTokensList), "PROBLEM WHILE REALLOC TOKENS LIST");

        switch (inStr.str[ind]) {
            case '+': case '-': 
                RUN_COMMAND(AddSubToken(&inStr, inTokensList, &tokensAmount, &ind), 
                                "PROBLEM WHILE ADDING SUB ADD");
                break;
            case '0': case '1': case '2': case '3': case '4':
            case '5': case '6': case '7': case '8': case '9': 
                RUN_COMMAND(NumberToken(&inStr, inTokensList, &tokensAmount, &ind), 
                                "PROBLEM WHILE ADDING NUMBER");
                break;
        
            case ' ': case '\n': case '\t': case '\r': break;
            default:
                return $ERR(WRIN, "SYNTAX ERROR: UNDEFINED CODE %.10s", inStr.str + ind);
        }
    }

    RUN_COMMAND(DtorData(&inStr, inTokensList, tokensAmount), "PROBLEM WHILE DTOR SCANNER DATA");

    $INFO("ending scaning(lexical analyze)");
    return statusCode;
}

errorStatus_e GetDataAndInit(const char *inFileName, tokenList_t *inTokensList, string_t *inStr)
{
    assert(inFileName);
    assert(inTokensList);
    $INFO("starting getting data and initing memory");
    errorStatus_e statusCode = OK;

    RUN_COMMAND(GetFileFull(inFileName, inStr), "PROBLEM WHILE GETTING IN FILE");

    inTokensList -> tokensList = (binTreeNode_t **) calloc(INIT_TOKENS_AMOUNT, sizeof(binTreeNode_t *));
    if (inTokensList -> tokensList == NULL) 
        return $ERR(WRIN, "NOT ENOUGH MEMORY WHILE ALLOCATION OF NODES LIST");
    
    inTokensList -> len = INIT_TOKENS_AMOUNT;

    $INFO("ending getting data and initing memory");
    return statusCode;
}

errorStatus_e DtorData(string_t *inStr, tokenList_t *inTokensList, size_t tokensAmount)
{
    assert(inStr);
    assert(inTokensList);

    free(inStr -> str);

    inTokensList -> tokensList = (binTreeNode_t **) realloc(inTokensList -> tokensList, tokensAmount * sizeof(binTreeNode_t *));
    inTokensList -> len = tokensAmount;

    return OK;
}

errorStatus_e ReallocTokensList(tokenList_t *TokensList)
{
    assert(TokensList);

    binTreeNode_t **temp = (binTreeNode_t **) realloc(TokensList -> tokensList, TokensList -> len * TOKENS_RESIZE * sizeof(binTreeNode_t *));
    if (!temp) return $ERR(NOMEM, "NOT ENOUGH MEMORY TO REALLOC TOKENS LIST FROM %zu TO %zu", TokensList -> len, TOKENS_RESIZE);

    TokensList -> tokensList = temp;
    TokensList -> len *= TOKENS_RESIZE;

    return OK;
}

errorStatus_e AddSubToken(string_t *inStr, tokenList_t *tokensList, size_t *tokensAmount, size_t *ind)
{
    assert(inStr);
    assert(tokensList);
    errorStatus_e statusCode = OK;

    if (*tokensAmount == 0 ||
    ( tokensList -> tokensList)[*tokensAmount - 1] -> val.nodeType      == OP_T   &&
    ((tokensList -> tokensList)[*tokensAmount - 1] -> val.nodeVal.opVal == OP_ADD ||
    ( tokensList -> tokensList)[*tokensAmount - 1] -> val.nodeVal.opVal == OP_SUB)) {
        RUN_COMMAND(NumberToken(inStr, tokensList, tokensAmount, ind),
            "PROBLEM WHILE CREATING TOKEN OF NUMBER WITH STRICT SIGN");
    }
    else {
        RUN_COMMAND(TreeNodeCreate(
            {.nodeType = OP_T, .nodeVal = {.opVal = (inStr -> str)[*ind] == '+' ? OP_ADD : OP_SUB}},
            &(tokensList -> tokensList)[*tokensAmount]), "PROBLEM WHILE COLLING CRATING ADD SUB NODE");
        
        (*tokensAmount)++;
    }

    return statusCode;
}

errorStatus_e NumberToken(string_t *inStr, tokenList_t *tokensList, size_t *tokensAmount, size_t *ind)
{
    assert(inStr);
    assert(tokensList);
    assert(tokensAmount);
    assert(ind);
    errorStatus_e statusCode = OK;

    char *end = NULL;

    double val = strtod((inStr -> str + *ind), &end);
    if (end == inStr -> str + *ind) return $ERR(WRIN, "ERROR IN INPUT in %10s", inStr -> str + *ind);
    *ind += end - (inStr -> str + *ind) - 1;

    RUN_COMMAND(TreeNodeCreate({.nodeType = CONST_T, .nodeVal = {.constVal = val}},
         &((tokensList -> tokensList)[*tokensAmount])), "PROBLEM WHILE CREATING CONST NODE");

    (*tokensAmount)++;

    return statusCode;
}
