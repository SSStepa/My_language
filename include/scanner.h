#ifndef SCANNER_H
#define SCANNER_H

#include "basic.h"
#include "binTree.h"

struct tokenList_t {
    binTreeNode_t **tokensList;
    size_t         len;
};

errorStatus_e Scanner       (const char *inFileName, tokenList_t *inNodePtr);

errorStatus_e GetDataAndInit(const char *inFileName, tokenList_t *inNodePtr, string_t *inStr);
errorStatus_e DtorData(string_t *inStr, tokenList_t *inTokensList, size_t tokensAmount);
errorStatus_e ReallocTokensList(tokenList_t *TokensList);

errorStatus_e AddSubToken(string_t *inStr, tokenList_t *tokensList, size_t *tokensAmount, size_t *ind);
errorStatus_e NumberToken(string_t *inStr, tokenList_t *tokensList, size_t *tokensAmount, size_t *ind);

const int INIT_TOKENS_AMOUNT = 512;
const int TOKENS_RESIZE = 2;

#endif