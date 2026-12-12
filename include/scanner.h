#ifndef SCANNER_H
#define SCANNER_H

#include "basic.h"
#include "binTree.h"


// -------------------------------- DSL -----------------------------------------------------
#define NEW_TOK (&((tokensList -> tokensList)[*tokensAmount]))
#define SYMB ((str -> str)[ind])
// -------------------------------- !DSL -----------------------------------------------------

struct tokenList_t {
    binTreeNode_t **tokensList;
    size_t         len;
};

enum tokenSymbol_e {
    LPAR_SYM     = '(',
    RPAR_SYM     = ')',
    UN_ADD_SYM   = '+',
    UN_SUB_SYM   = '-',
    NEW_LINE_SYM = '\n',
    COMMENT_SYM  = '/',
};

const reservedWord_t RESERVED_WORDS[] = {
    {TOK_ASSIGN, "сейчас"     },
    {TOK_ADD,    "выстрелить" },
    {TOK_SUB,    "упасть"     },
    {TOK_MULT,   "напиться"   },
    {TOK_DIV,    "умереть"    },
    {TOK_BEGIN,  "камера"     },
    {TOK_END,    "снято"      },
    {TOK_LPAR,   "("          },
    {TOK_RPAR,   ")"          },

    {TOK_BLANK,  "на"         },
    {TOK_BLANK,  "как"        },
    {TOK_BLANK,  "раз"        },
    {TOK_BLANK,  "раза"       },
    {TOK_BLANK,  "в"          },
    {TOK_BLANK,  "сцене"      },
    {TOK_UNDEF, ""},
};

errorStatus_e Scanner       (const char *inFileName, tokenList_t *inNodePtr);

errorStatus_e GetDataAndInit(const char *inFileName, tokenList_t *inNodePtr, string_t *inStr);
errorStatus_e DtorData(string_t *inStr, tokenList_t *inTokensList, size_t tokensAmount);
errorStatus_e ReallocTokensList(tokenList_t *TokensList);

errorStatus_e RaiseSyntaxError(string_t *str, size_t ind, size_t line, const char *message);

errorStatus_e SkipComment(string_t *str, size_t *ind, size_t *line);

errorStatus_e AddSubToken(string_t *inStr, tokenList_t *tokensList, size_t *tokensAmount, size_t *ind);
errorStatus_e NumberToken(string_t *inStr, tokenList_t *tokensList, size_t *tokensAmount, size_t *ind, size_t line);

errorStatus_e ReservedToken(tokenList_t *tokensList, size_t *tokensAmount, reservedWords_e code);
errorStatus_e IdentifierToken(string_t *inStr, tokenList_t *tokensList, size_t *tokensAmount, size_t *ind, size_t line);


const int INIT_TOKENS_AMOUNT = 512;
const int TOKENS_RESIZE = 2;

#define MAX_WORD_LEN 50

#endif