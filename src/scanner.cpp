#include "../include/scanner.h"
#include <ctype.h>
#include <windows.h>

int main()
{
    SetConsoleCP(1251);       
    SetConsoleOutputCP(1251); 

    InitLogDir();

    tokenList_t tokensList = {};
    const char *inFile = "../../in.txt";
    string_t str = {};

    Scanner(inFile, &tokensList, &str);

    binTree_t tree = {};

    GetGrammar(&tokensList, &(tree.data), str.str);

    TreeDump(&tree);

    return OK;
}

errorStatus_e Scanner(const char *inFileName, tokenList_t *inTokensList, string_t *inStr)
{
    assert(inFileName);
    assert(inTokensList);
    assert(inStr);
    $INFO("starting scaning(lexical analyze)");
    errorStatus_e statusCode = OK;

    size_t tokensAmount =  0;
    RUN_COMMAND(GetDataAndInit(inFileName, inTokensList, inStr), "PROBLEM WHILE GETTING DATA AND INITING");

    size_t linesAmount  =  0;
    for (size_t ind = 0; ind < inStr -> len; ind++) {
        if (tokensAmount == inTokensList -> len) 
            RUN_COMMAND(ReallocTokensList(inTokensList), "PROBLEM WHILE REALLOC TOKENS LIST");
        
        if (SYMB == NEW_LINE_SYM) linesAmount++;
        else if (isspace(SYMB))   continue;

        else if (SYMB == LPAR_SYM  ) {RUN_COMMAND(ReservedToken(inTokensList, &tokensAmount, TOK_LPAR, linesAmount,   &SYMB), "PROBLEM WHILE CREATING LPAR")}
        else if (SYMB == RPAR_SYM  ) {RUN_COMMAND(ReservedToken(inTokensList, &tokensAmount, TOK_RPAR, linesAmount,   &SYMB), "PROBLEM WHILE CREATING RPAR")}
        else if (SYMB == DIVIDE_SYM) {RUN_COMMAND(ReservedToken(inTokensList, &tokensAmount, TOK_DIVIDE, linesAmount, &SYMB), "PROBLEM WHILE CREATING DIVIDE")}
        else if (SYMB == COMMA_SYM ) {RUN_COMMAND(ReservedToken(inTokensList, &tokensAmount, TOK_COMMA, linesAmount,  &SYMB), "PROBLEM WHILE CREATING COMMA")}
        
        else if (SYMB == COMMENT_SYM) {
            RUN_COMMAND(SkipComment    (inStr, &ind, &linesAmount),                             "PROBLEM WHILE SKIPING COMMENT"  );
        } 
        else if (isdigit(SYMB) || SYMB == UN_ADD_SYM || SYMB == UN_SUB_SYM) {
            RUN_COMMAND(NumberToken    (inStr, inTokensList, &tokensAmount, &ind, linesAmount), "PROBLEM WHILE ADDING NUMBER"    );
        } 
        else { 
            RUN_COMMAND(IdentifierToken(inStr, inTokensList, &tokensAmount, &ind, linesAmount), "PROBLEM WITH FINDING IDENTIFIER");
        }
    }

    RUN_COMMAND(DtorData(inTokensList, tokensAmount), "PROBLEM WHILE DTOR SCANNER DATA");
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

errorStatus_e DtorData(tokenList_t *inTokensList, size_t tokensAmount)
{
    assert(inTokensList);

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

errorStatus_e NumberToken(string_t *inStr, tokenList_t *tokensList, size_t *tokensAmount, size_t *indPtr, size_t line)
{
    assert(inStr);
    assert(tokensList);
    assert(tokensAmount);
    assert(indPtr);
    errorStatus_e statusCode = OK;

    size_t ind = *indPtr;
    char *end = NULL;

    double val = strtod((inStr -> str + ind), &end);
    if (end == inStr -> str + ind) return $ERR(WRIN, "ERROR IN INPUT in %10s", inStr -> str + ind);
    ind += end - (inStr -> str + ind) - 1;

    RUN_COMMAND(TreeNodeCreate({.nodeType = CONST_T, .nodeVal = {.constVal = val}, .line = line, .ptrToPlace = &SYMB}, NEW_TOK), "PROBLEM WHILE CREATING CONST NODE");

    (*tokensAmount)++;
    *indPtr = ind;

    return statusCode;
}

errorStatus_e SkipComment(string_t *inStr, size_t *indPtr, size_t *line)
{
    assert(inStr);
    assert(indPtr);
    assert(line);

    size_t ind = *indPtr;
    ind++;

    if (SYMB == COMMENT_SYM) {
        ind++;

        while (ind + 1 < inStr -> len && SYMB != NEW_LINE_SYM) ind++;
        (*line)++;
    }
    else if (SYMB == IN_COMMENT_SYM) {
        ind++;
        while (ind + 1 < inStr -> len && !(SYMB == IN_COMMENT_SYM && (inStr -> str)[ind + 1] == COMMENT_SYM)) {
            if (SYMB == '\n') (*line)++;
            ind++;
        }
        if (ind + 1 >= inStr -> len) {
            RaiseSyntaxErrorScanner(inStr, ind, *line, "unclosed comment");
            return $ERR(WRIN, "UNCLOSED COMMENT");
        }
        ind++;
    } 
    else {
        RaiseSyntaxErrorScanner(inStr, ind, *line, "unexpected usage of /(not a comment)");
        return $ERR(WRIN, "UNEXPECTED /");
    }

    *indPtr = ind;
    return OK;
}


errorStatus_e RaiseSyntaxErrorScanner(string_t *str, size_t ind, size_t line, const char *message)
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

errorStatus_e ReservedToken(tokenList_t *tokensList, size_t *tokensAmount, reservedWords_e code, size_t line, char *ptrToInd)
{
    assert(tokensList);
    assert(tokensAmount);
    assert(ptrToInd);
    errorStatus_e statusCode = OK;

    RUN_COMMAND(TreeNodeCreate({.nodeType = RESERVER_T, .nodeVal = {.reservedVal = code}, .line = line, .ptrToPlace = ptrToInd}, NEW_TOK), 
    "PROBLEM WHILE CREATING LPAR NODE");
    
    (*tokensAmount)++;

    return OK;
}

errorStatus_e IdentifierToken(string_t *inStr, tokenList_t *tokensList, size_t *tokensAmount, size_t *indPtr, size_t line)
{
    assert(inStr);
    assert(tokensList);
    assert(tokensAmount);
    assert(indPtr);
    errorStatus_e statusCode = OK;

    size_t ind = *indPtr;
    char buff[MAX_WORD_LEN + 2] = "";

    if (sscanf(inStr -> str + ind, "%1[a-zA-Zà-ÿÀ-ÿ]", buff) != 1) {
        RaiseSyntaxErrorScanner(inStr, ind, line, "incorrect symbol in the begining of name");
        return $ERR(WRIN, "INCORRECT INPUT SYMBOL");
    }

    int step = 0;
    sscanf(inStr -> str + ind + 1, "%" NUM_TO_STR(MAX_WORD_LEN) "[a-zA-Zà-ÿÀ-ÿ0-9_]%n", buff + 1, &step);

    if (CheckIsIdReserved(buff, step, inStr, tokensList, tokensAmount, indPtr, line) == OK) return OK;

    ind += step;
    char *idCopy = strdup(buff); 
    if (!idCopy) return $ERR(NOMEM, "NOT ENOUGH MEMORY FOR ID");
    RUN_COMMAND(TreeNodeCreate({.nodeType = ID_T, .nodeVal = {.tokenVal = idCopy}, .line = line, .ptrToPlace = &SYMB}, NEW_TOK), 
    "PROBLEM WHILE CREATING IDENTIFIER NODE");
    
    (*tokensAmount)++;
    *indPtr = ind;

    return statusCode;
}

errorStatus_e CheckIsIdReserved(char *buff, size_t step, string_t *inStr, tokenList_t *tokensList, size_t *tokensAmount, size_t *indPtr, size_t line)
{
    assert(inStr);
    assert(tokensList);
    assert(tokensAmount);
    assert(indPtr);
    errorStatus_e statusCode = OK;

    size_t ind = *indPtr;

    size_t i = 0;
    while (RESERVED_WORDS[i].key != TOK_UNDEF) {
        if (strncmp(buff, RESERVED_WORDS[i].name, step + 1) == 0) {
            if (RESERVED_WORDS[i].key == TOK_BLANK) {
                *indPtr += strlen(RESERVED_WORDS[i].name);
                return OK;
            }

            if (strncmp(inStr -> str + ind, RESERVED_WORDS[i].name, strlen(RESERVED_WORDS[i].name)) == 0) {
                RUN_COMMAND(ReservedToken(tokensList, tokensAmount, RESERVED_WORDS[i].key, line, &SYMB), "PROBLEM WHILE ADDING RESERVED WORD %s", RESERVED_WORDS[i].name)
                *indPtr += strlen(RESERVED_WORDS[i].name);
                return OK;
            } else {
                RaiseSyntaxErrorScanner(inStr, ind, line, "command started as reserved but finished in other way");
                return WRIN;
            }
        }
        i++;
    }

    *indPtr = ind;
    return WRIN;
}
