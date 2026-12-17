#ifndef SCANNER_H
#define SCANNER_H

#include "basic.h"
#include "binTree.h"
#include "recDown.h"


// -------------------------------- DSL -----------------------------------------------------

#define CREATE_RES(arg) {RUN_COMMAND(ReservedToken(inTokensList, &tokensAmount, arg, linesAmount,   &SYMB), "PROBLEM WHILE CREATING RES")}

#define NEW_TOK (&((tokensList -> tokensList)[*tokensAmount]))
#define SYMB ((inStr -> str)[ind])
// -------------------------------- !DSL -----------------------------------------------------

enum tokenSymbol_e {
    LPAR_SYM       = '(',
    RPAR_SYM       = ')',
    UN_ADD_SYM     = '+',
    UN_SUB_SYM     = '-',
    NEW_LINE_SYM   = '\n',
    COMMENT_SYM    = '/',
    IN_COMMENT_SYM = '*',
    DIVIDE_SYM     = ';',
    COMMA_SYM      = ',',
};

struct reservedWord_t {
    reservedWords_e   key;
    const char *const name;
};

const reservedWord_t RESERVED_WORDS[] = {
    {TOK_ASSIGN,   "сейчас"              },
    {TOK_ADD,      "стреляет"            },
    {TOK_SUB,      "падает"              },
    {TOK_MULT,     "прыгает"             },
    {TOK_DIV,      "ранен"               },
    {TOK_BEGIN,    "камера"              },
    {TOK_END,      "снято"               },
    {TOK_LPAR,     "("                   },
    {TOK_RPAR,     ")"                   },
    {TOK_IF,       "снимаем если"        },
    {TOK_WHILE,    "будем снимать пока"  },
    {TOK_NEW_FUNC, "новая сцена"         },
    {TOK_NEW_VAR,  "актёр"               },
    {TOK_CALL,     "как в сцене"         },
    {TOK_RET,      "и того наснимали"    },

    {TOK_BLANK,  "раз"        },
    {TOK_BLANK,  "раза"       },
    {TOK_UNDEF, ""},
};

errorStatus_e Scanner       (const char *inFileName, tokenList_t *inNodePtr, string_t *inStr);

errorStatus_e GetDataAndInit(const char *inFileName, tokenList_t *inNodePtr, string_t *inStr);
errorStatus_e DtorData(tokenList_t *inTokensList, size_t tokensAmount);
errorStatus_e ReallocTokensList(tokenList_t *TokensList);

errorStatus_e RaiseSyntaxErrorScanner(string_t *str, size_t ind, size_t line, const char *message);

errorStatus_e SkipComment(string_t *str, size_t *ind, size_t *line);

errorStatus_e NumberToken(string_t *inStr, tokenList_t *tokensList, size_t *tokensAmount, size_t *ind, size_t line);
errorStatus_e ReservedToken(tokenList_t *tokensList, size_t *tokensAmount, reservedWords_e code, size_t line, char *ptrToConnect);
errorStatus_e IdentifierToken(string_t *inStr, tokenList_t *tokensList, size_t *tokensAmount, size_t *ind, size_t line);
errorStatus_e CheckIsIdReserved(char *buff, size_t step, string_t *inStr, tokenList_t *tokensList, size_t *tokensAmount, size_t *indPtr, size_t line);


const int INIT_TOKENS_AMOUNT = 512;
const int TOKENS_RESIZE = 2;

#define MAX_WORD_LEN 50

#endif