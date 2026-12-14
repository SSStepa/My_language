#ifndef REC_DOWN_H
#define REC_DOWN_H

#include "basic.h"
#include "binTree.h"

const int MAX_VAR_NAME_LEN = 20;

//---------------------------------- DSL ----------------------------------------

#define TOKEN      ((  tokensList -> tokensList)[data -> ind])
#define TOKEN_L    ((( tokensList -> tokensList)[data -> ind]) -> left )
#define TOKEN_R    ((( tokensList -> tokensList)[data -> ind]) -> right)
#define TOK_TYPE   ((((tokensList -> tokensList)[data -> ind]) -> val).nodeType)
#define TOKEN_C    ((((tokensList -> tokensList)[data -> ind]) -> val).nodeVal.constVal   )
#define TOKEN_T    ((((tokensList -> tokensList)[data -> ind]) -> val).nodeVal.tokenVal   )
#define TOKEN_IND  ((((tokensList -> tokensList)[data -> ind]) -> val).nodeVal.tableIndVal)
#define TOKEN_RES  ((((tokensList -> tokensList)[data -> ind]) -> val).nodeVal.reservedVal)

#define CHECK_R(quality) (TOK_TYPE == RESERVER_T && TOKEN_RES == quality)
#define CHECK_R_NEXT(quality) ((((tokensList -> tokensList)[data -> ind + 1] -> val).nodeType) == RESERVER_T && \
                             ((((tokensList -> tokensList)[data -> ind + 1]) -> val).nodeVal.reservedVal) == quality)

//---------------------------------- !DSL ----------------------------------------

const int INIT_NAMES_TABLE_CAPACITY = 20;
const int SCOPES_AMOUNT = 10;

enum nameTypes_e {
    FUNC_NAME,
    VAR_NAME,
};

struct nameInfo_t {
    char       *name;
    size_t      scope;
    nameTypes_e type;

};

struct namesTable_t {
    nameInfo_t *namesTable;
    size_t      amount;
    size_t     *availableScopes;
    size_t      availableAmount;
    size_t      len;
};

struct innerData_t {
    size_t       ind;
    size_t       scope;
    size_t       maxScope;
    namesTable_t namesTable;

    char *lineStart;
};

errorStatus_e GetGrammar       (tokenList_t *tokensList, binTreeNode_t **node, char *lineStart);
errorStatus_e GetFunctionType  (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetFunctionName  (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetFunctionArgs  (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetFunctionBody  (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetFunctionReturn(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetBlock         (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetOperation     (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetAssignment    (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetIf            (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetWhile         (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetExpression    (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetTerm          (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetPrimary       (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetNumber        (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetVariable      (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetVariableType  (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetCall          (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetCallArgs      (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);

errorStatus_e InitInnerData(innerData_t *data, char *lineStart);
errorStatus_e RaiseSyntaxErrorDown(tokenList_t *tokensList, innerData_t *data, const char *message);

#endif
