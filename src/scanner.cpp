#include "../include/scanner.h"
#include <ctype.h>
#include <windows.h>

int main()
{
    SetConsoleCP(1251);       
    SetConsoleOutputCP(1251); 

    InitLogDir();
    tokenList_t tokensList = {};
    const char *inFile = "in.txt";

    Scanner(inFile, &tokensList);

    return OK;
}

errorStatus_e Scanner(const char *inFileName, tokenList_t *inTokensList)
{
    assert(inFileName);
    assert(inTokensList);
    $INFO("starting scaning(lexical analyze)");
    errorStatus_e statusCode = OK;

    string_t inStr      = {};
    size_t tokensAmount =  0;
    RUN_COMMAND(GetDataAndInit(inFileName, inTokensList, &inStr), "PROBLEM WHILE GETTING DATA AND INITING");

    size_t linesAmount  =  0;
    for (size_t ind = 0; ind < inStr.len; ind++) {
        printf("%c\n", inStr.str[ind]);
        if (tokensAmount == inTokensList -> len) 
            RUN_COMMAND(ReallocTokensList(inTokensList), "PROBLEM WHILE REALLOC TOKENS LIST");
        
        if (inStr.str[ind] == NEW_LINE_SYM) linesAmount++;
        else if (isspace(inStr.str[ind]))   continue;
        
        else if (inStr.str[ind] == COMMENT_SYM) {
            RUN_COMMAND(SkipComment    (&inStr, &ind, &linesAmount),                             "PROBLEM WHILE SKIPING COMMENT"  );
        } 
        else if (isdigit(inStr.str[ind]) || inStr.str[ind] == UN_ADD_SYM || inStr.str[ind] == UN_SUB_SYM) {
            RUN_COMMAND(NumberToken    (&inStr, inTokensList, &tokensAmount, &ind, linesAmount), "PROBLEM WHILE ADDING NUMBER"    );
        } 
        else { 
            RUN_COMMAND(IdentifierToken(&inStr, inTokensList, &tokensAmount, &ind, linesAmount), "PROBLEM WITH FINDING IDENTIFIER");
        }
    }

    RUN_COMMAND(DtorData(&inStr, inTokensList, tokensAmount), "PROBLEM WHILE DTOR SCANNER DATA");

    for (int i = 0; i < tokensAmount - 1; i++) {
        (inTokensList -> tokensList[i])->right = (inTokensList -> tokensList[i + 1]);
    }

    binTree_t tree = {};
    tree.data = (inTokensList -> tokensList[0]);
    TreeDump(&tree);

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

errorStatus_e NumberToken(string_t *inStr, tokenList_t *tokensList, size_t *tokensAmount, size_t *ind, size_t line)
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

errorStatus_e SkipComment(string_t *str, size_t *ind, size_t *line)
{
    assert(str);
    assert(ind);

    if ((str -> str)[*ind] == '/' && (str -> str)[*ind + 1] == '*') {
        *ind += 2;
        while (*ind + 1 < str -> len && ((str -> str)[*ind] != '*' && (str -> str)[*ind + 1] != '/')) {
            if ((str -> str)[*ind] == '\n') (*line)++;
            (*ind)++;
        }
        if (*ind + 1 >= str->len) {
            RaiseSyntaxError(str, *ind, *line, "unclosed comment");
            return $ERR(WRIN, "UNCLOSED COMMENT");
        }
        (*ind)++;
        return OK;
    } else {
        RaiseSyntaxError(str, *ind, *line, "unexpected usage of /(not a comment)");
        return $ERR(WRIN, "UNEXPECTED /");
    }
}


errorStatus_e RaiseSyntaxError(string_t *str, size_t ind, size_t line, const char *message)
{
    assert(str);
    assert(message);

    size_t errorPlace = ind;
    while (ind > 0 && (str -> str)[ind - 1] != '\n') {
        ind--;
    }

    int lineLen = (int) strcspn(str->str + ind, "\n");
    int offset  = (int) (errorPlace - ind); 

    printf(RED "ERROR" COLOR_RESET " IN LINE %zu: %s \n %.*s  \n", line + 1, message, lineLen, str -> str + ind);
    for(int i = 0; i <= offset; i++) putchar(' ');
    printf(RED "^" COLOR_RESET);

    return OK;
}

errorStatus_e ReservedToken(tokenList_t *tokensList, size_t *tokensAmount, reservedWords_e code)
{
    assert(tokensList);
    assert(tokensAmount);
    errorStatus_e statusCode = OK;

    RUN_COMMAND(TreeNodeCreate({.nodeType = RESERVER_T, .nodeVal = {.reservedVal = code}}, NEW_TOK), 
    "PROBLEM WHILE CREATING LPAR NODE");
    
    (*tokensAmount)++;

    return OK;
}

errorStatus_e IdentifierToken(string_t *inStr, tokenList_t *tokensList, size_t *tokensAmount, size_t *ind, size_t line)
{
    assert(inStr);
    assert(tokensList);
    assert(tokensAmount);
    assert(ind);
    errorStatus_e statusCode = OK;

    char buff[MAX_WORD_LEN + 2] = "";

    if (sscanf(inStr -> str + *ind, "%1[a-zA-Zà-ÿÀ-ÿ]", buff) != 1) {
        RaiseSyntaxError(inStr, *ind, line, "incorrect symbol in the begining of name");
        return $ERR(WRIN, "INCORRECT INPUT SYMBOL");
    }
    (*ind)++;

    int step = 0;
    sscanf(inStr -> str + *ind, "%" NUM_TO_STR(MAX_WORD_LEN) "[a-zA-Zà-ÿÀ-ÿ0-9_]%n", buff + 1, &step);
    *ind += step - 1;

    size_t i = 0;
    while (RESERVED_WORDS[i].key != TOK_UNDEF) {
        if (strcmp(buff, RESERVED_WORDS[i].name) == 0) {
            if (RESERVED_WORDS[i].key == TOK_BLANK) {
                i++;
                continue;
            }

            RUN_COMMAND(TreeNodeCreate({.nodeType = RESERVER_T, .nodeVal = {.reservedVal = RESERVED_WORDS[i].key}}, NEW_TOK), 
        "PROBLEM WHILE CREATING RESERVED NODE");
            (*tokensAmount)++;
            return statusCode;
        }
        i++;
    }

    char *idCopy = strdup(buff); 
    if (!idCopy) return $ERR(NOMEM, "NOT ENOUGH MEMORY FOR ID");
    RUN_COMMAND(TreeNodeCreate({.nodeType = ID_T, .nodeVal = {.tokenVal = idCopy}}, NEW_TOK), 
    "PROBLEM WHILE CREATING IDENTIFIER NODE");
    
    (*tokensAmount)++;

    return statusCode;
}
