#ifndef BACKEND_H
#define BACKEND_H

#include "basic.h"
#include "binTree.h"

#define OUT_ASM(...) fprintf(outFile, __VA_ARGS__);

const int MAX_VARS_IN_FUNC = 64;

struct backInnerData_t {
    size_t jmpInd;
    size_t offset;
    char **namesTable;
};

errorStatus_e InitBackData(backInnerData_t *data);

errorStatus_e CompNode        (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompVar         (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompID          (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompAssignment  (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompAdd         (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompSub         (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompMult        (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompDiv         (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompConst       (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompDivider     (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompIf          (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompWhile       (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompCall        (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompFunction    (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompFunctionRet (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompCallArg     (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompFunctionArgs(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompBegin       (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);
errorStatus_e CompEnd         (binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data);

errorStatus_e CompMyStdio(FILE *outFile);

errorStatus_e (*const AsmFuncList[])(binTreeNode_t *inNode, FILE *outFile, backInnerData_t *data) = {
    CompAssignment,
    CompAdd,
    CompSub,
    CompMult,
    CompDiv,
    CompBegin,
    CompEnd,

    CompDiv,
    CompDiv,

    CompIf,
    CompWhile,

    CompFunction,

    CompVar,

    CompCall,
    CompFunctionRet,

    CompDivider,
};

#endif
