#ifndef BIN_TREE
#define BIN_TREE

#include "basic.h"

const int COMMAND_MAX_LEN = 120;

#define MAX_IN_NODE 10

const char *const MAIN_FUNCTION_NAME = "ДжонУик";

enum NodeType_e {
    CONST_T,
    VAR_T,
    FUNC_T,
    RESERVER_T,

    ID_T,
};

enum reservedWords_e {
    TOK_UNDEF      = -1,

    TOK_ASSIGN         ,
    TOK_ADD            ,
    TOK_SUB            ,
    TOK_MULT           ,
    TOK_DIV            ,
    
    TOK_BEGIN          ,
    TOK_END            ,

    TOK_LPAR           , 
    TOK_RPAR           , 

    TOK_IF             , 
    TOK_WHILE          , 

    TOK_NEW_FUNC       ,
    TOK_NEW_VAR        ,
    TOK_CALL           ,
    TOK_RET            ,

    TOK_DIVIDE         ,
    TOK_COMMA          ,

    TOK_BLANK          , 
    TOK_IDENTIFIER     ,
    TOK_NUM            ,
};

union nodeVal {
    double           constVal;
    reservedWords_e  reservedVal;
    char            *tokenVal;
    size_t           tableIndVal;
};

struct Node_t {
    NodeType_e nodeType;
    nodeVal    nodeVal; 

   size_t line;
   char  *ptrToPlace;
};

typedef Node_t binTreeNodeVal_t;
#define PRINTF_NODE_VAL ("%lg" (node -> val).nodeVal)

struct binTreeNode_t {
   binTreeNodeVal_t val;
   binTreeNode_t   *left;
   binTreeNode_t   *right;

};

struct reservedOut_t {
    reservedWords_e   key;
    const char *const name;
};

struct tokenList_t {
    binTreeNode_t **tokensList;
    size_t         len;
};

const reservedOut_t RESERVED_WORDS_OUT[] = {
    {TOK_ASSIGN,   "="        },
    {TOK_ADD,      "+"        },
    {TOK_SUB,      "-"        },
    {TOK_MULT,     "*"        },
    {TOK_DIV,      "/"        },
    {TOK_BEGIN,    "{"        },
    {TOK_END,      "}"        },
    {TOK_LPAR,     "("        },
    {TOK_RPAR,     ")"        },
    {TOK_IF,       "if"       },
    {TOK_WHILE,    "while"    },
    {TOK_NEW_FUNC, "def"      },
    {TOK_NEW_VAR,  "var"      },
    {TOK_CALL,     "call"     },
    {TOK_RET,      "ret"      },
    {TOK_DIVIDE,   ";"        },
    {TOK_COMMA,    ","        },

    {TOK_BLANK,  "раз"        },
    {TOK_BLANK,  "раза"       },
    {TOK_UNDEF, ""},
};

//--------------------------- DSL ------------------------------------------

#define NODE_T     (node -> val).nodeType
#define NODE_CONST (node -> val).nodeVal.constVal
#define NODE_IND   (node -> val).nodeVal.tableIndVal
#define NODE_RES   (node -> val).nodeVal.reservedVal
#define NODE_TOK   (node -> val).nodeVal.tokenVal

//--------------------------- !DSL ----------------------------------------



struct binTree_t {
    binTreeNode_t *data;

    ON_DBG(
        debuggingInfo_t debuggingData;

        binTreeNode_t *ptrToLastUsedNode;
    )
};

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

/**
 * creation of tree. Initializes debugging info.
 * do almost nothing in basic realization
 * 
 * @param [out] tree pointer to tree to create.
 * 
 * When debugging:
 * @param [in] variableName         name of variable in which tree is created.
 * @param [in] fileCreationName     name of file in which tree is created.
 * @param [in] functionCreationName name of function in which tree is created 
 * @param [in] lineCreationNumber   number of line in which tree is created 
 */
errorStatus_e TreeCtor(binTree_t *tree ON_DBG(, const char *variableName, const char *fileCreationName, const char *functionCreationName, const int lineCreationNumber));

/**
 * Dtor of tree. frees all nodes in dynamic memory.
 * 
 * @param [out] tree pointer to tree to deconstruct.
 */
errorStatus_e TreeDtor(binTree_t *tree);

/**
 * Dump for all Tree. Calls recursive TreeNodeDump for all tree. 
 * 
 * @param [in] tree tree to dump
 */
errorStatus_e TreeDump(const binTree_t *tree);
errorStatus_e OutTreeInfo(const binTree_t *tree, logFiles_t *logs);

errorStatus_e ConstNodeDump(const binTreeNode_t *node, logFiles_t *logs);
errorStatus_e IdNodeDump(const binTreeNode_t *node, logFiles_t *logs);
errorStatus_e ReservedNodeDump(const binTreeNode_t *node, logFiles_t *logs);

/**
 * Recursive function to dump one node
 * As a result dumps all tree to graphviz and out.
 * 
 * @param [in] node node to dump
 * @param [in] logs struct with different log files
 */
errorStatus_e TreeNodeDump(const binTreeNode_t *node, logFiles_t *logs);

/**
 * Creates node and gives value to it.
 * Sets left and right children to 0. connects created node to passed pointer
 * 
 * @param [in] val value which is given to new node 
 * @param [out] createdNodePtr pointer in which new node pointer to is saved(so it can be field in parent node) 
 */
errorStatus_e TreeNodeCreate(binTreeNodeVal_t val, binTreeNode_t **createdNodePtr);

/**
 * deletes node and all it's children recursively.
 * 
 * @param [in, out] deleteNodePtr pointer to node to delete
 */
errorStatus_e TreeNodeDelete(binTreeNode_t **deleteNodePtr);

/**
 * prints tree recursively in preorder form
 * 
 * @param [in] node node to print
 */
errorStatus_e TreePrintPreorder(const binTreeNode_t *node);

/**
 * prints tree recursively in inorder form
 * 
 * @param [in] node node to print
 */
errorStatus_e TreePrintInorder(const binTreeNode_t *node);

/**
 * prints tree recursively in postorder form
 * 
 * @param [in] node node to print
 */
errorStatus_e TreePrintPostorder(const binTreeNode_t *node);

/**
 * macro to call TreeCtor with debugging info args auto adding.
 */
#define TREE_CTOR(tree) TreeCtor(tree ON_DBG(, TO_STR(tree), __FILE__, __FUNCTION__, __LINE__));

/**
 * macro to call TreeNodeCreatee with debuging info add
 */
#define TREE_NODE_CREATE(val, createdNodePtr, tree)     \
    TreeNodeCreate(val, createdNodePtr);                 \
    ON_DBG(                                             \
        (tree).ptrToLastUsedNode = *(createdNodePtr);     \
        TreeDump(&(tree));                              \
    )                       

/**
 * macro to call TreeDeleteCreate with debuging info add
 */
#define TREE_NODE_DELETE(deleteNodePtr, tree)           \
    TreeNodeDelete(deleteNodePtr);                      \
    ON_DBG(                                             \
        tree.ptrToLastUsedNode = *(deleteNodePtr);      \
        TreeDump(&(tree));                              \
    )

errorStatus_e ReadDataAndCreateTree(binTree_t *tree, string_t *inString, FILE *inFile, bool *varsExistList);
errorStatus_e AddNodeToTree(binTreeNode_t **ptrToConnect, char **ptrToRead, bool *varsExistList);
errorStatus_e GetNodeVal(binTreeNodeVal_t *outVal, char **ptrToRead, bool *varsExistList);
bool CheckSymbolAndMove(char **ptrLineToCheck, char Symbol);

errorStatus_e VarNodeDump(const binTreeNode_t *node, logFiles_t *logs);

#define BUFF_NODE_SIZE 63

errorStatus_e OutTreeIntoFile(binTreeNode_t *node, FILE *outFile, nameInfo_t *table);
errorStatus_e GetTreeFromStr(binTreeNode_t **node, char **line);
#endif