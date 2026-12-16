#ifndef DE_FRONT_H
#define DE_FRONT_H

#include "binTree.h"
#include "basic.h"

#define WR_CODE(...) fprintf(data -> outFile, __VA_ARGS__)

struct outData_t {
    size_t tabs;
    FILE *outFile;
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
    {TOK_DIVIDE,   ";"                   },
    {TOK_COMMA,    ","                   },

    {TOK_BLANK,    "раз"                 },
    {TOK_BLANK,    "раза"                },
    {TOK_UNDEF,    ""                    },
};

errorStatus_e DeNode   (binTreeNode_t *inNode, outData_t *data);
errorStatus_e DeConst  (binTreeNode_t *inNode, outData_t *data);
errorStatus_e DeVar    (binTreeNode_t *inNode, outData_t *data);
errorStatus_e DeAssign (binTreeNode_t *inNode, outData_t *data);
errorStatus_e DeInOpp  (binTreeNode_t *inNode, outData_t *data);
errorStatus_e DePreOpp (binTreeNode_t *inNode, outData_t *data);
errorStatus_e DeCall   (binTreeNode_t *inNode, outData_t *data);
errorStatus_e DeUnOpp  (binTreeNode_t *inNode, outData_t *data);
errorStatus_e DeBegin  (binTreeNode_t *inNode, outData_t *data);
errorStatus_e DeEnd    (binTreeNode_t *inNode, outData_t *data);
errorStatus_e DeDivider(binTreeNode_t *inNode, outData_t *data);
errorStatus_e DeComma  (binTreeNode_t *inNode, outData_t *data);
errorStatus_e DeFunc   (binTreeNode_t *inNode, outData_t *data);

void PrintTabs(outData_t *data);
int GetOpPriority(reservedWords_e tokType);
int GetNodePriority(binTreeNode_t *inNode);
bool IsBlockNode(binTreeNode_t *inNode);

errorStatus_e (*const DE_RESERVED_FUNCS[])(binTreeNode_t *inNode, outData_t *data) = {
    DeAssign,  
    DeInOpp,
    DeInOpp,
    DeInOpp, 
    DeInOpp,
    DeBegin,  
    DeEnd,  

    DeInOpp,   // skip
    DeInOpp,   // skip

    DePreOpp, 
    DePreOpp,
    DeFunc,   
    DeUnOpp,
    DeCall,    
    DeUnOpp,   

    DeDivider,
    DeComma,
};

#endif