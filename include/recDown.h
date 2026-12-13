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
//---------------------------------- !DSL ----------------------------------------

const int INIT_NAMES_TABLE_CAPACITY = 20;

enum nameTypes_e {
    FUNC_NAME,
    VAR_NAME,
};

struct nameInfo_t {
    char       *name;
    size_t      scope;
    nameTypes_e type;
    size_t      offset;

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
    namesTable_t namesTable;
};

errorStatus_e GetGrammar   (tokenList_t *tokensList, binTreeNode_t **node);
errorStatus_e GetExpression(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetTerm      (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetPrimary   (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);
errorStatus_e GetNumber    (tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data);

errorStatus_e InitInnerData(innerData_t *data);
errorStatus_e RaiseSyntaxErrorDown(tokenList_t *tokensList, innerData_t *data, const char *message);

#endif
