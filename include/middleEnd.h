#ifndef MIDDLE_END
#define MIDDLE_END

#include "./binTree.h"
#include "./basic.h"

errorStatus_e OptimizeTree(binTree_t *tree);
errorStatus_e ConstFold(binTreeNode_t *inNode, bool *isChanged);
errorStatus_e AlgebraSimpl(binTreeNode_t **node, bool *isChanged);
errorStatus_e RelocateNode(binTreeNode_t **node, binTreeNode_t *delNode, binTreeNode_t *reconNode);

#endif 