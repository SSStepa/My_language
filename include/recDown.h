#ifndef REC_DOWN_H
#define REC_DOWN_H

#include "basic.h"
#include "binTree.h"

const int MAX_VAR_NAME_LEN = 20;

errorStatus_e GetGrammar   (char  *inLine, binTreeNode_t **node);
errorStatus_e GetExpression(char **inLine, binTreeNode_t **node);
errorStatus_e GetTerm      (char **inLine, binTreeNode_t **node);
errorStatus_e GetDegrees   (char **inLine, binTreeNode_t **node);
errorStatus_e GetPrimary   (char **inLine, binTreeNode_t **node);
errorStatus_e GetNumber    (char **inLine, binTreeNode_t **node);

#endif
