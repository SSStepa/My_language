#include "../include/binTree.h"

#include <stdio.h>

errorStatus_e TreeCtor(binTree_t *tree
     ON_DBG(, const char *variableName, const char *fileCreationName, const char *functionCreationName, const int lineCreationNumber)
)
{
    assert(tree);
    ON_DBG(
        assert(variableName);
        assert(fileCreationName);
        assert(functionCreationName);
        assert(lineCreationNumber > 0);
    )

    $INFO("Starting initing of tree");

    tree -> data = 0;

    ON_DBG(
        INIT_DEBUGGING_INFO(
            tree -> debuggingData,
            variableName,
            fileCreationName,
            functionCreationName,
            lineCreationNumber
        );
    )
    $INFO("Ending initing of tree");

    return OK;
}

errorStatus_e TreeDtor(binTree_t *tree)
{
    assert(tree);

    $INFO("Starting tree deconstruction");

    errorStatus_e statusCode = OK;

    RUN_COMMAND(TreeNodeDelete(&(tree -> data)), "PROBLEM WHILE DELETING ALL TREE");

    $INFO("Ending tree deconstruction");

    return statusCode;
}

errorStatus_e TreeDump(const binTree_t *tree)
{
    assert(tree);

    errorStatus_e statusCode = OK;
    $INFO("Starting dump of tree <%s>", (tree -> debuggingData).variableName);

    logFiles_t logs = {};

    LOGS_START();
    RUN_COMMAND(OutTreeInfo(tree, &logs), "PROBLEM WHILE OUTING TREE");
    LOG_END();

    static size_t dumpNumber = 0;
    dumpNumber++;

    char commandName[COMMAND_MAX_LEN] = {};
    sprintf(commandName, "iconv -f CP1251 -t UTF-8 %s >RECODE%s", GRAPHVIZ_TEXT_FILE, GRAPHVIZ_TEXT_FILE);
    system(commandName);
    sprintf(commandName, "\"\"C:\\Program Files\\Graphviz\\bin\\dot.exe\" RECODE%s -Tpng -o .\\%s%zu.png\"", GRAPHVIZ_TEXT_FILE, GRAPHVIZ_OUT_BASE, dumpNumber);
    system(commandName);

    $INFO("Ending dump of stack <%s>", (tree -> debuggingData).variableName);
    return statusCode;
}



errorStatus_e OutTreeInfo(const binTree_t *tree, logFiles_t *logs)
{
    assert(tree);
    assert(logs);

    errorStatus_e statusCode = OK;

    ON_DBG(
        LOG_PRINTF("Hi, I'm dump off tree called because of err:%d and has err message <%s>\n", (tree -> debuggingData).err, (tree -> debuggingData).errorText);
    )

    fprintf(logs -> graphvizFile, "digraph {\n");
    fprintf(logs -> graphvizFile, "node [shape=Mcircle, style=filled, color=\"#800000\", fillcolor=\"#FF0000\"];\n");
    fprintf(logs -> graphvizFile, "edge [arrowsize=0.8, color=\"#030352\", penwidth=1];\n");

    

    TreeNodeDump(tree -> data, logs);

    fprintf(logs -> graphvizFile, "}\n");


    return statusCode;
}

errorStatus_e TreeNodeDump(const binTreeNode_t *node, logFiles_t *logs)
{
    assert(logs);

    errorStatus_e statusCode = OK;

    if (node == 0)
        return OK;
    
    LOG_PRINTF("(");
    RUN_COMMAND(TreeNodeDump(node -> left, logs), "PROBLEM WHILE PRINTING LEFT CHILD");

    switch(NODE_T) {
        case CONST_T:            ConstNodeDump      (node, logs);   break;
        case VAR_T: case FUNC_T: VarNodeDump(node, logs);           break;
        case ID_T:               IdNodeDump         (node, logs);   break;
        case RESERVER_T:         ReservedNodeDump   (node, logs);   break;
        default:
            return $ERR(WRIN, "UNSUPPORTED NODE TYPE");
    }

    if (node -> left)
        fprintf(logs -> graphvizFile, "N%p -> N%p\n", node, node -> left);
    if (node -> right)
        fprintf(logs -> graphvizFile, "N%p -> N%p\n", node, node -> right);

    RUN_COMMAND(TreeNodeDump(node -> right, logs), "PROBLEM WHILE PRINTING RIGHT CHILD");
    LOG_PRINTF(")");

    return OK;
}

errorStatus_e ConstNodeDump(const binTreeNode_t *node, logFiles_t *logs)
{
    assert(node);
    assert(logs);
    $INFO("starting loging node %p as a const", node);

    fprintf(logs -> graphvizFile, "N%p [shape=record, label=\"{%lg}\", fillcolor=\"#C0C0FF\" color=\"#000080\"]\n", node, NODE_CONST);
    LOG_PRINTF("const: %lg", NODE_CONST);

    $INFO("ending loging node %p as a const", node);
    return OK;
}

errorStatus_e IdNodeDump(const binTreeNode_t *node, logFiles_t *logs)
{
    assert(node);
    assert(logs);
    $INFO("starting loging node %p as a id", node);

    fprintf(logs -> graphvizFile, "N%p [shape=Mrecord, label=\"{%s}\", fillcolor=\"#3feb81\" color=\"#025a17\"]\n", node, (node -> val).nodeVal.tokenVal);
    LOG_PRINTF("id: %s",(node -> val).nodeVal.tokenVal);

    $INFO("ending loging node %p as a id", node);
    return OK;
}

errorStatus_e VarNodeDump(const binTreeNode_t *node, logFiles_t *logs)
{
    assert(node);
    assert(logs);
    $INFO("starting loging node %p as a var", node);

    fprintf(logs -> graphvizFile, "N%p [shape=Mrecord, label=\"{%zu}\", fillcolor=\"#3feb81\" color=\"#025a17\"]\n", node, (node -> val).nodeVal.tableIndVal);
    LOG_PRINTF("id: %zu",(node -> val).nodeVal.tableIndVal);

    $INFO("ending loging node %p as a var", node);
    return OK;
}

errorStatus_e ReservedNodeDump(const binTreeNode_t *node, logFiles_t *logs)
{
    assert(node);
    assert(logs);
    $INFO("starting loging node %p as an operator", node);

    fprintf(logs -> graphvizFile, "N%p [shape=circle, label=\"%s\", fillcolor=\"#cd09d0\" color=\"#3c0367\"]\n", node, RESERVED_WORDS_OUT[NODE_RES].name);
    LOG_PRINTF("op: %s", RESERVED_WORDS_OUT[NODE_RES].name);

    $INFO("ending loging node %p as an operator", node);
    return OK;
}

errorStatus_e TreeNodeCreate(binTreeNodeVal_t val, binTreeNode_t **createdNodePtr)
{
    assert(createdNodePtr);
    $INFO("Starting creating new node which will be connected to <%p>", createdNodePtr);

    binTreeNode_t* newNode = (binTreeNode_t *) calloc(1, sizeof(binTreeNode_t));
    if (newNode == NULL) {
        return $ERR(NOMEM, "NOT ENOUGH MEMORY TO CREATE NEW NODE");
    }

    newNode -> val = val;
    *createdNodePtr = newNode;
    
    $INFO("Ending creating new node which will be connected to <%p>", createdNodePtr);
    return OK;
}

errorStatus_e TreeNodeDelete(binTreeNode_t **deleteNodePtr)
{
    assert(deleteNodePtr);
    $INFO("Staring deleting node which will is connected to <%p>", deleteNodePtr);

    if (*deleteNodePtr == NULL)
        return OK;

    TreeNodeDelete(&((*deleteNodePtr) -> left));
    TreeNodeDelete(&((*deleteNodePtr) -> right));

    free(*deleteNodePtr);
    *deleteNodePtr = 0;

    $INFO("Ending deleting node which will is connected to <%p>", deleteNodePtr);
    return OK;
}

bool CheckSymbolAndMove(char **ptrLineToCheck, char Symbol)
{
    assert(ptrLineToCheck);
    assert(*ptrLineToCheck);

    if (**ptrLineToCheck != Symbol) 
        return false;
    
    (*ptrLineToCheck)++;

    return true;
}

errorStatus_e OutTreeIntoFile(binTreeNode_t *node, FILE *outFile, nameInfo_t *table)
{
    assert(outFile);
    assert(table);

    if (!node) {
        fprintf(outFile, "(nil)");
        return OK;
    }
    
    fprintf(outFile, "(");

    switch (NODE_T)
    {
    case CONST_T:
        fprintf(outFile, "%lg", NODE_CONST);
        break;
    case RESERVER_T:
        fprintf(outFile, "%s", RESERVED_WORDS_OUT[NODE_RES].name);
        break;
    case FUNC_T: case VAR_T:
        fprintf(outFile, "%s", table[NODE_IND].name);
        break;
    case ID_T:
        fprintf(outFile, "%s", NODE_TOK);
        break;
    default:
        return $ERR(WRIN, "UNSUPORTED IN TYPE");
    }

    OutTreeIntoFile(node -> left,  outFile, table);
    OutTreeIntoFile(node -> right, outFile, table);

    fprintf(outFile, ")");

    return OK;
}

errorStatus_e GetTreeFromStr(binTreeNode_t **node, char **linePtr)
{
    assert(linePtr);

    int step = 0;
    if (!CheckSymbolAndMove(linePtr, '(')) return WRIN;

    if (strncmp("nil", *linePtr, 3) == 0) {
        *linePtr += 3;
        if (!CheckSymbolAndMove(linePtr, ')')) return WRIN;
        return OK;
    }

    double val = 0;
    if (sscanf(*linePtr, "%lg%n", &val, &step) == 1) {
        *linePtr += step;
        TreeNodeCreate({.nodeType = CONST_T, .nodeVal = {.constVal = val}}, node);
    }
    else {
        char buff[BUFF_NODE_SIZE + 1] = {};
        sscanf(*linePtr, "%" NUM_TO_STR(BUFF_NODE_SIZE) "[^(]%n", buff, &step);
        *linePtr += step;
        int i = 0;
        while (RESERVED_WORDS_OUT[i].key != TOK_UNDEF) {
            if (strcmp(buff, RESERVED_WORDS_OUT[i].name) == 0) {
                TreeNodeCreate({.nodeType = RESERVER_T, .nodeVal = {.reservedVal = RESERVED_WORDS_OUT[i].key}}, node);
                break;
            }
            i++;
        }
        if (RESERVED_WORDS_OUT[i].key == TOK_UNDEF) {
            char *name = strdup(buff);
            if (!name) return $ERR(NOMEM, "NOT ENOUGH MEMORY");
            TreeNodeCreate({.nodeType = ID_T, .nodeVal = {.tokenVal = name}}, node);
        }
    }


    GetTreeFromStr(&((*node) -> left ), linePtr);
    GetTreeFromStr(&((*node) -> right), linePtr);

    if (!CheckSymbolAndMove(linePtr, ')')) return WRIN;

    return OK;
}
