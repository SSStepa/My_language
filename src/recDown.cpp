#include "../include/recDown.h"

errorStatus_e GetGrammar(tokenList_t *tokensList, binTreeNode_t **node, char *lineStart)
{
    assert(tokensList);
    assert(node);
    assert(lineStart);
    $INFO("starting Grammar");
    errorStatus_e statusCode = OK;

    innerData_t dataP = {};
    innerData_t *data = &dataP;
    RUN_COMMAND(InitInnerData(&dataP, lineStart), "PROBLEM WHILE INNER DATA INIT");


    // for (size_t ind = 0; ind < tokensList -> len; ind++) {
    //     if      (GetFunction    (tokensList, node, &ind) == OK) continue;
    //     else RaiseSyntaxErrorDown(tokensList, node, &ind);
    // }

    dataP.ind = 0;
    while (dataP.ind < tokensList -> len) {
        RUN_COMMAND(GetBlock(tokensList, node, data), "NOT VALID BLOCK");

        while (*node != NULL) {
            node = &((*node) -> right);
        }
    }

    $INFO("ending Grammar");
    return statusCode;
}

errorStatus_e InitInnerData(innerData_t *data, char *lineStart)
{
    assert(data);
    assert(lineStart);

    (data -> namesTable).namesTable = (nameInfo_t *) calloc(INIT_NAMES_TABLE_CAPACITY, sizeof(nameInfo_t));
    if (!(data -> namesTable).namesTable) {
        return $ERR(NOMEM, "NOT ENOUGH MEMORY TO GET VARS NAME TABLE");
    }
    (data -> namesTable).len = INIT_NAMES_TABLE_CAPACITY;

    (data -> namesTable).availableScopes = (size_t *) calloc(SCOPES_AMOUNT, sizeof(size_t));
    if (!(data -> namesTable).availableScopes) {
        return $ERR(NOMEM, "NOT ENOUGH MEMORY TO GET SCOPES TABLE");
    }
    (data -> namesTable).availableAmount += 1;

    data -> lineStart = lineStart;

    return OK;
}

// errorStatus_e GetFunction(tokenList_t *tokensList, binTreeNode_t **node, size_t *ind)
// {
//     assert(tokensList);
//     assert(node);
//     assert(ind);
//     $INFO("starting parsing Function");
//     errorStatus_e statusCode = OK;

//     if (TOK_TYPE == RESERVER_T && TOKEN_R == TOK_NEW_FUNC) {
//         *node = TOKEN;
//         (*ind)++;
//     } else WRIN;

    
    
//     $INFO("ending parsing Function");
//     return statusCode;
// }

// errorStatus_e GetFunctionType(tokenList_t *tokensList, binTreeNode_t **node, size_t *ind)
// {
//     assert(tokensList);
//     assert(node);
//     assert(ind);
//     $INFO("starting parsing Function");
//     errorStatus_e statusCode = OK;


//     $INFO("ending parsing Function");
//     return OK;
// }

errorStatus_e GetBlock(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing Block");
    errorStatus_e statusCode = OK;

    if (CHECK_R(TOK_BEGIN)) {
        data -> scope = ++(data -> maxScope);
        (data -> namesTable).availableScopes[((data -> namesTable).availableAmount)++] = data -> scope;
        (data -> ind)++;

        if (CHECK_R(TOK_END)) {
            RaiseSyntaxErrorDown(tokensList, data, "empty block is not allowed");
            return $ERR(WRIN, "EMPTY BLOCK");
        }

        while (data -> ind < tokensList -> len && !CHECK_R(TOK_END)) {
            RUN_COMMAND(GetOperation(tokensList, node, data), "PROBLEM WHILE GETTING OPERATION");
            node = &((*node) -> right);
        }

        if (CHECK_R(TOK_END)) {
            (data -> ind)++;
            ((data -> namesTable).availableAmount)--;
            data -> scope = (data -> namesTable).availableScopes[(data -> namesTable).availableAmount - 1];
        } else {
            RaiseSyntaxErrorDown(tokensList, data, "no closing END for BEGIN");
            return $ERR(WRIN, "NO CLOSING END");
        }
    } else {
        RUN_COMMAND(GetOperation(tokensList, node, data), "PROBLEM WHILE GETTING OPERATION");
    }

    $INFO("ending parsing Block");
    return statusCode;
}

errorStatus_e GetOperation(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing Operation");
    errorStatus_e statusCode = OK;

    if (CHECK_R(TOK_IF)) {
        RUN_COMMAND(GetIf(tokensList, node, data), "PROBLEM WHILE GETTING IF");
    } 
    else if (CHECK_R(TOK_WHILE)) {
        RUN_COMMAND(GetWhile(tokensList, node, data), "PROBLEM WHILE GETTING WHILE");
    } 
    else {
        RUN_COMMAND(GetAssignment(tokensList, node, data), "PROBLEM WHILE GETTING ASSIGNMENT");

        if (!CHECK_R(TOK_DIVIDE)) {
            RaiseSyntaxErrorDown(tokensList, data, "no ; in the end of command");
            return $ERR(WRIN, "NO ;");
        }
        TOKEN_L = *node;
        *node   = TOKEN;
        (data -> ind)++;
    }

    $INFO("ending parsing Operation");
    return statusCode;
}

errorStatus_e GetIf(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing If");
    errorStatus_e statusCode = OK;

    if (CHECK_R(TOK_IF)) {
        *node = TOKEN;
        (data -> ind)++;

        if (!CHECK_R(TOK_LPAR)) {
            RaiseSyntaxErrorDown(tokensList, data, "no If statement");
            return $ERR(WRIN, "NO IF STATEMENT");
        }
        TOKEN_RES = TOK_DIVIDE;
        TOKEN_L = *node;
        *node = TOKEN;
        (data -> ind)++;

        RUN_COMMAND(GetExpression(tokensList, &((*node) -> left -> left), data), "PROBLEM WHILE GETTING IF EXPRESSION");
        if (!CHECK_R(TOK_RPAR)) {
            RaiseSyntaxErrorDown(tokensList, data, "no If statement");
            return $ERR(WRIN, "NO IF STATEMENT");
        }
        (data -> ind)++;

        RUN_COMMAND(GetBlock(tokensList, &((*node) -> left -> right), data), "PROBLEM WHILE PARSING IF BLOCK");

        $INFO("ending parsing If");
        return statusCode;
    } else return WRIN;
}
        
errorStatus_e GetWhile(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing While");
    errorStatus_e statusCode = OK;

    if (CHECK_R(TOK_WHILE)) {
        *node = TOKEN;
        (data -> ind)++;

        if (!CHECK_R(TOK_LPAR)) {
            RaiseSyntaxErrorDown(tokensList, data, "no If statement");
            return $ERR(WRIN, "NO IF STATEMENT");
        }
        TOKEN_RES = TOK_DIVIDE;
        TOKEN_L = *node;
        *node = TOKEN;
        (data -> ind)++;

        RUN_COMMAND(GetExpression(tokensList, &((*node) -> left -> left), data), "PROBLEM WHILE GETTING IF EXPRESSION");
        if (!CHECK_R(TOK_RPAR)) {
            RaiseSyntaxErrorDown(tokensList, data, "no If statement");
            return $ERR(WRIN, "NO IF STATEMENT");
        }
        (data -> ind)++;

        RUN_COMMAND(GetBlock(tokensList, &((*node) -> left -> right), data), "PROBLEM WHILE PARSING IF BLOCK");

        $INFO("ending parsing While");
        return statusCode;
    } else return WRIN;
}

errorStatus_e GetAssignment(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing Assignment");
    errorStatus_e statusCode = OK;

    bool isDeclaration = false;
    if (CHECK_R(TOK_NEW_VAR)) {
        RUN_COMMAND(GetVariableType(tokensList, node, data), "PROBLEM WHILE GETTING VAR TYPE");
        node = &((*node) -> left);
        isDeclaration = true;
    }
    binTreeNode_t **dummyNode = node;

    if (isDeclaration || (TOK_TYPE == ID_T && CHECK_R_NEXT(TOK_ASSIGN))) {
        RUN_COMMAND(GetVariable(tokensList, dummyNode, data), "PROBLEM WHILE GETTING VAR");

        if (!CHECK_R(TOK_ASSIGN)) {
            RaiseSyntaxErrorDown(tokensList, data, "no initialization for var");
            return $ERR(WRIN, "UNINIT VAR");
        }
        TOKEN_L = *dummyNode;
        *node = TOKEN;
        dummyNode = &TOKEN_R;
        (data -> ind)++;
    }
    RUN_COMMAND(GetExpression(tokensList, dummyNode, data), "PROBLEM WHILE GETTING EXPRESSION");

    $INFO("ending parsing Assignment");
    return statusCode;
}

errorStatus_e GetExpression(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing Expression");
    errorStatus_e statusCode = OK;
    
    binTreeNode_t *val = NULL;
    if (GetTerm(tokensList, node, data) != OK) {
        RaiseSyntaxErrorDown(tokensList, data, "no expression");
    }

    while (TOK_TYPE == RESERVER_T && (TOKEN_RES == TOK_ADD || TOKEN_RES == TOK_SUB)) {
        
        val = TOKEN;
        val -> left = *node;
        (data -> ind)++;

        if (GetTerm(tokensList, node, data) != OK) {
            RaiseSyntaxErrorDown(tokensList, data, "no expression after sign");
        }

        val -> right = *node;
        *node = val;
    }
    
    $INFO("ending parsing Expression");
    return statusCode;
}

errorStatus_e GetTerm(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing Term");
    errorStatus_e statusCode = OK;

     binTreeNode_t *val = NULL;
    if (GetPrimary(tokensList, node, data) != OK) {
        RaiseSyntaxErrorDown(tokensList, data, "no expression");
    }

    while (TOK_TYPE == RESERVER_T && (TOKEN_RES == TOK_MULT || TOKEN_RES == TOK_DIV)) {
        
        val = TOKEN;
        val -> left = *node;
        (data -> ind)++;

        if (GetPrimary(tokensList, node, data) != OK) {
            RaiseSyntaxErrorDown(tokensList, data, "no expression after sign");
        }

        val -> right = *node;
        *node = val;
    }
    
    $INFO("ending parsing Term");
    return statusCode;
}

errorStatus_e GetPrimary(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing Primary");
    errorStatus_e statusCode = OK;

    if (CHECK_R(TOK_LPAR)) {
        (data -> ind)++;
        RUN_COMMAND(GetExpression(tokensList, node, data), "PROBLEM WHILE COUNTING SUB EXPRESSION");

        if (!CHECK_R(TOK_RPAR)) {
            RaiseSyntaxErrorDown(tokensList, data, "no closing )");
            return $ERR(WRIN, "NO CLOSING ) FOR EXPRESSION");
        }
        (data -> ind)++;

    } else if (GetNumber(tokensList, node, data) == OK) ;
    else {RUN_COMMAND(GetVariable(tokensList, node, data), "NO NUMBER AND VAR BUT SHOULD BE");}

    $INFO("ending parsing Primary");
    return statusCode;
}

errorStatus_e GetNumber(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing Number");

    if (TOK_TYPE == CONST_T) {
        *node = TOKEN;
        (data -> ind)++;
    }
    else 
        return WRIN;

    $INFO("ending parsing Number");
    return OK;
}

errorStatus_e GetVariable(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing Variable");
    errorStatus_e statusCode = OK;

    for (size_t j = (data -> namesTable).availableAmount; j > 0 ; j--) {
        size_t scope = (data -> namesTable).availableScopes[j - 1];
        for (size_t i = 0; i < (data -> namesTable).amount; i++) {
            nameInfo_t *entry = &(data -> namesTable).namesTable[i];

            if (entry -> scope == scope && strcmp(entry -> name, TOKEN_T) == 0 && entry -> type == VAR_NAME) {
                TOK_TYPE = VAR_T;
                free(TOKEN_T);
                TOKEN_IND = i; 

                *node = TOKEN;
                (data -> ind)++;

                $INFO("ending parsing Variable");
                return statusCode;
            }
        }
    }

    RaiseSyntaxErrorDown(tokensList, data, "variable was not declared in the scope");
    return $ERR(WRIN, "UNDECLARED VARIABLE");
}

errorStatus_e GetVariableType(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing Variable type");
    errorStatus_e statusCode = OK;

    if (CHECK_R(TOK_NEW_VAR)) {
        *node = TOKEN;
        (data -> ind)++;

        for (size_t i = 0; i < (data -> namesTable).amount; i++) {
            nameInfo_t *entry = &(data -> namesTable).namesTable[i];
            if (entry -> scope == data -> scope && strcmp(entry -> name, TOKEN_T) == 0 && entry -> type == VAR_NAME) {
                RaiseSyntaxErrorDown(tokensList, data, "reinit of var");
                return $ERR(WRIN, "REINIT OF VAR");
            }
        }
        char *name = strdup(TOKEN_T);
        
        (data -> namesTable).namesTable[((data -> namesTable).amount)++] = {
            .name = name, 
            .scope = data -> scope, 
            .type = VAR_NAME,

        };
    } 
    else return WRIN;

    $INFO("ending parsing Variable type");
    return statusCode;
}

errorStatus_e RaiseSyntaxErrorDown(tokenList_t *tokensList, innerData_t *data, const char *message)
{
    assert(tokensList);
    assert(data);

    const char *place = (TOKEN -> val).ptrToPlace;

    size_t step = 0;
    while (place - step - 1 > data -> lineStart && *(place - step - 1) != '\n') {
        step++;
    }

    const char *lineStart = place - step;
    size_t lineLen = strcspn(lineStart, "\n");

    printf(RED "ERROR" COLOR_RESET " IN LINE %zu: %s\n %.*s\n ",
           (TOKEN -> val).line + 1, message, (int) lineLen, lineStart);

    for (size_t i = 0; i < step; i++) {
        putchar(' ');
    }
    printf(RED "^\n" COLOR_RESET);

    return OK;
}
