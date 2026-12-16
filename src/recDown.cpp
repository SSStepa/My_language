#include "../include/recDown.h"

errorStatus_e GetGrammar(tokenList_t *tokensList, binTreeNode_t **node, char *lineStart, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(lineStart);
    assert(data);
    $INFO("starting Grammar");
    errorStatus_e statusCode = OK;

    RUN_COMMAND(InitInnerData(data, lineStart), "PROBLEM WHILE INNER DATA INIT");

    while (data -> ind < tokensList -> len) {
        RUN_COMMAND(GetFunctionType(tokensList, node, data), "NOT VALID BLOCK");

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

    data -> ind = 0;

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
    
    ((data -> namesTable).namesTable)[((data -> namesTable).amount)++] = {.name = "показать", .scope = 0, .type = FUNC_NAME};
    ((data -> namesTable).namesTable)[((data -> namesTable).amount)++] = {.name = "смотрим¬ орень", .scope = 0, .type = FUNC_NAME};
    

    data -> lineStart = lineStart;

    return OK;
}

errorStatus_e GetFunctionType(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing Function type");
    errorStatus_e statusCode = OK;

    if (!CHECK_R(TOK_NEW_FUNC)) return WRIN;

    *node = TOKEN;
    (data -> ind)++;
    if (TOK_TYPE != ID_T) {
        RaiseSyntaxErrorDown(tokensList, data, "func name expected");
        return $ERR(WRIN, "FUNC NAME EXPECTED");
    }

    for (size_t i = 0; i < (data -> namesTable).amount; i++) {
        nameInfo_t *entry = &(data -> namesTable).namesTable[i];
        if (entry -> scope == 0 && entry -> type == FUNC_NAME && strcmp(entry -> name, TOKEN_T) == 0) {
            RaiseSyntaxErrorDown(tokensList, data, "reinit of func");
            return $ERR(WRIN, "REINIT OF VAR");
        }
    }
    char *name = strdup(TOKEN_T);
    
    (data -> namesTable).namesTable[((data -> namesTable).amount)++] = {
        .name  = name, 
        .scope = 0,
        .type  = FUNC_NAME,
    };

    RUN_COMMAND(GetFunctionName(tokensList, &((*node) -> left), data), "PROBLEM WHILE GETTING FUNCTION NAME");

     data -> scope = ++(data -> maxScope);
    (data -> namesTable).availableScopes[((data -> namesTable).availableAmount)++] = data -> scope;

    RUN_COMMAND(GetFunctionArgs(tokensList, &((*node) -> left -> left  ), data), "PROBLEM WHILE GETTING FUNCTION ARGS");
    RUN_COMMAND(GetFunctionBody(tokensList, &((*node) -> left  -> right), data), "PROBLEM WHILE GETTING FUNCTION BODY");
    

    data -> scope = 0;
    ((data -> namesTable).availableAmount)--;
    
    $INFO("ending parsing Function type");
    return statusCode;
}

errorStatus_e GetFunctionName(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing Function name");
    errorStatus_e statusCode = OK;

    if (TOK_TYPE != ID_T) {
        RaiseSyntaxErrorDown(tokensList, data, "function name expected");
        return $ERR(WRIN, "FUNC NAME EXPECTED");
    }

    for (size_t i = 0; i < (data -> namesTable).amount; i++) {
        nameInfo_t *entry = &(data -> namesTable).namesTable[i];

        if (entry -> scope == 0 && entry -> type == FUNC_NAME && strcmp(entry -> name, TOKEN_T) == 0) {
            TOK_TYPE = FUNC_T;
            free(TOKEN_T);
            TOKEN_IND = i; 

            *node = TOKEN;
            (data -> ind)++;

            $INFO("ending parsing Function name");
            return statusCode;
        }
    }

    RaiseSyntaxErrorDown(tokensList, data, "function was not declared");
    return $ERR(WRIN, "UNDECLARED FUNCTION");
}

errorStatus_e GetFunctionArgs(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing Function args");
    errorStatus_e statusCode = OK;

    if (!CHECK_R(TOK_LPAR)) {
        RaiseSyntaxErrorDown(tokensList, data, "no '(' in func definition");
        return $ERR(WRIN, "NO (");
    }
    (data -> ind)++;

    while(CHECK_R(TOK_NEW_VAR)) {
        RUN_COMMAND(GetVariableType(tokensList,    node,             data), "PROBLEM WHILE GETTING VAR TYPE");
        RUN_COMMAND(GetVariable    (tokensList, &((*node) -> left), data), "PROBLEM WHILE GETTING VAR NAME");
        node = &((*node) -> right);
        if (!CHECK_R(TOK_COMMA))
            break;
        (data -> ind)++;
    }

    if (!CHECK_R(TOK_RPAR)) {
        RaiseSyntaxErrorDown(tokensList, data, "no ')' in func definition");
        return $ERR(WRIN, "NO )");
    }
    (data -> ind)++;

    $INFO("ending parsing Function args");
    return statusCode;
}

errorStatus_e GetFunctionBody(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing Function body");
    errorStatus_e statusCode = OK;

    if (!CHECK_R(TOK_BEGIN)) {
        RaiseSyntaxErrorDown(tokensList, data, "no opening for func body");
        return $ERR(WRIN, "NO OPENING FOR FUNC BODY");
    }
    (data -> ind)++;

    while (!CHECK_R(TOK_RET) && !CHECK_R(TOK_END)) {
        RUN_COMMAND(GetBlock(tokensList, node, data), "PROBLEM WHILE GETTING FUNCTION BLOCK");
        while (*node != NULL)
            node = &((*node) -> right);
    }

    RUN_COMMAND(GetFunctionReturn(tokensList, node, data), "PROBLEM WHILE GETTING FUNCTION RET");

    if (!CHECK_R(TOK_END)) {
        RaiseSyntaxErrorDown(tokensList, data, "no closing for func body");
        return $ERR(WRIN, "NO OPENING FOR FUNC BODY");
    }
    (data -> ind)++;

    $INFO("ending parsing Function body");
    return statusCode;
}

errorStatus_e GetFunctionReturn(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing function return");
    errorStatus_e statusCode = OK;

    if (!CHECK_R(TOK_RET)) {
        RaiseSyntaxErrorDown(tokensList, data, "no return in function");
        return $ERR(WRIN, "NO RETURN");
    }
    *node = TOKEN;
    (data -> ind)++;
    
    RUN_COMMAND(GetExpression(tokensList, &((*node) -> left), data), "PROBLEM WHILE GETTING RET EXPRESSION");

    if (!CHECK_R(TOK_DIVIDE)) {
        RaiseSyntaxErrorDown(tokensList, data, "NO ; in the return");
        return $ERR(WRIN, "NO ; IN RETURN");
    }
    TOKEN_L = *node;
    *node = TOKEN;
    (data -> ind)++;

    $INFO("starting parsing function return");
    return statusCode;
}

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

        *node = TOKEN;
        node = &((*node) -> left);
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
            *node = TOKEN;
            node = &((*node) -> left);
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
    else if (CHECK_R(TOK_RET)) {
        RUN_COMMAND(GetFunctionReturn(tokensList, node, data), "PROBLEM WHILE GETTING WHILE");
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
        RaiseSyntaxErrorDown(tokensList, data, "no expression"); // TODO: getter union setter union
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
    else if (GetCall(tokensList, node, data) == OK) ;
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

            if (entry -> scope == scope && entry -> type == VAR_NAME && strcmp(entry -> name, TOKEN_T) == 0) {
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

errorStatus_e GetCall(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing function call");
    errorStatus_e statusCode = OK;

    if (!CHECK_R(TOK_CALL)) return WRIN;

    *node = TOKEN;
    (data -> ind)++;

    RUN_COMMAND(GetFunctionName(tokensList, &((*node) -> left ), data), "PROBLEM WHILE GETTING CALL FUNCTION NAME");
    RUN_COMMAND(GetCallArgs    (tokensList, &((*node) -> right), data), "PROBLEM WHILE GETTING CALL PARAMS");

    $INFO("ending parsing function call");
    return statusCode;
}

errorStatus_e GetCallArgs(tokenList_t *tokensList, binTreeNode_t **node, innerData_t *data)
{
    assert(tokensList);
    assert(node);
    assert(data);
    $INFO("starting parsing function call args");
    errorStatus_e statusCode = OK;

    if (!CHECK_R(TOK_LPAR)) {
        RaiseSyntaxErrorDown(tokensList, data, "no '(' in func call");
        return $ERR(WRIN, "NO (");
    }
    (data -> ind)++;

    if (!CHECK_R(TOK_RPAR)) {
        while(true) {
            RUN_COMMAND(GetExpression(tokensList, node, data), "PROBLEM WHILE GETTING VAR NAME");
            if (!CHECK_R(TOK_COMMA))
                break;
            
            TOKEN_L = *node;
            *node = TOKEN;
            node = &TOKEN_R;
            (data -> ind)++;
        }
    }

    if (!CHECK_R(TOK_RPAR)) {
        RaiseSyntaxErrorDown(tokensList, data, "no ')' in func call");
        return $ERR(WRIN, "NO )");
    }
    (data -> ind)++;

    $INFO("ending parsing function call args");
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

errorStatus_e CheckIfIsMain(innerData_t *data)
{
    assert(data);

    for (size_t ind = 0; ind < (data -> namesTable).amount; ind++) {
        nameInfo_t *entry = &(data -> namesTable).namesTable[ind];
        if (entry -> scope == 0 && entry -> type == FUNC_NAME && strcmp(MAIN_FUNCTION_NAME, entry -> name) == 0) {
            return OK;
        }

    }

    return $ERR(WRIN, "NO MAIN FUNCTION");
}