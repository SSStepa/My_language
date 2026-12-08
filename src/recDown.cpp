#include "../include/recDown.h"

int main()
{
    const char *hah = "in.txt";

    string_t str = {};

    GetFileFull(hah, &str);

    binTree_t tree = {};

    GetGrammar(str.str, &tree.data);

    TreeDump(&tree);

    return 0;
}

errorStatus_e GetGrammar(char *inLine, binTreeNode_t **node)
{
    assert(inLine);
    assert(node);
    $INFO("starting Grammar");
    errorStatus_e statusCode = OK;

    RUN_COMMAND(GetExpression(&inLine, node), "PROBLEM WHILE FINDING EXPRESSION");

    if (!CheckSymbolAndMove(&inLine, '$')) return $ERR(WRIN, "NO $ IN THE END");

    $INFO("ending Grammar");
    return statusCode;
}

errorStatus_e GetExpression(char **inLine, binTreeNode_t **node)
{
    assert(inLine);
    assert(node);
    $INFO("starting parsing Expression from %10s", *inLine);
    errorStatus_e statusCode = OK;
    
    binTreeNode_t *val = NULL;

    RUN_COMMAND(GetTerm(inLine, node), "PROBLEM WITH TERM");
    
    while (CheckSymbolAndMove(inLine, '+') || CheckSymbolAndMove(inLine, '-')) {
        RUN_COMMAND(
            TreeNodeCreate({.nodeType = OP_T, .nodeVal = {.opVal = (*inLine)[-1] == '+' ? OP_ADD : OP_SUB}}, &val),
            "PROBLEM WHILE CREATING SUM NODE"
        );

        RUN_COMMAND(GetTerm(inLine, &(val -> right)), "PROBLEM WITH TERM in while at %10s", *inLine);

        val -> left = *node;
        *node = val;
    }
    
    $INFO("ending parsing Expression from %10s", *inLine);
    return statusCode;
}

errorStatus_e GetTerm(char **inLine, binTreeNode_t **node)
{
    assert(inLine);
    assert(node);
    $INFO("starting parsing Term from %10s", *inLine);
    errorStatus_e statusCode = OK;

    binTreeNode_t *val = NULL;

    RUN_COMMAND(GetDegrees(inLine, node), "PROBLEM WITH TERM");
    
    while (CheckSymbolAndMove(inLine, '*') || CheckSymbolAndMove(inLine, '/')) {
        RUN_COMMAND(
            TreeNodeCreate({.nodeType = OP_T, .nodeVal = {.opVal = (*inLine)[-1] == '*' ? OP_MULT : OP_DIV}}, &val),
            "PROBLEM WHILE CREATING SUM NODE"
        );

        RUN_COMMAND(GetDegrees(inLine, &(val -> right)), "PROBLEM WITH TERM in while at %10s", *inLine);

        val -> left = *node;
        *node = val;
    }

    $INFO("ending parsing Term from %10s", *inLine);
    return statusCode;
}

errorStatus_e GetDegrees(char **inLine, binTreeNode_t **node)
{
    assert(inLine);
    assert(node);
    $INFO("starting parsing Degrees from %10s", *inLine);
    errorStatus_e statusCode = OK;

    binTreeNode_t *val = NULL;

    RUN_COMMAND(GetPrimary(inLine, node), "PROBLEM WITH TERM");
    
    if (CheckSymbolAndMove(inLine, '^')) {
        RUN_COMMAND(
            TreeNodeCreate({.nodeType = OP_T, .nodeVal = {.opVal = OP_DEG}}, &val),
            "PROBLEM WHILE CREATING SUM NODE"
        );

        RUN_COMMAND(GetDegrees(inLine, &(val -> right)), "PROBLEM WITH TERM in while at %10s", *inLine);

        val -> left = *node;
        *node = val;
    }

    $INFO("ending parsing Degree from %10s", *inLine);
    return statusCode;
}

errorStatus_e GetPrimary(char **inLine, binTreeNode_t **node)
{
    assert(inLine);
    assert(node);
    $INFO("starting parsing Primary from %10s", *inLine);
    errorStatus_e statusCode = OK;

    if (CheckSymbolAndMove(inLine, '(')) {
        RUN_COMMAND(GetExpression(inLine, node), "PROBLEM WHILE COUNTING SUB EXPRESSION");
        if (!CheckSymbolAndMove(inLine, ')')) return $ERR(WRIN, "NO CLOSING ) FOR EXPRESSION");

    } else
        RUN_COMMAND(GetNumber(inLine, node), "PROBLEM WHILE GETTING NUMBER");

    $INFO("ending parsing Primary from %10s", *inLine);
    return statusCode;
}

errorStatus_e GetNumber(char **inLine, binTreeNode_t **node)
{
    assert(inLine);
    assert(node);
    $INFO("starting parsing Number from %10s", *inLine);
    errorStatus_e statusCode = OK;

    int    len = 0;
    double val = 0;
    if (sscanf(*inLine, "%lg%n", &val, &len) != 1) return WRIN;
    *inLine += len;

    RUN_COMMAND(TreeNodeCreate({.nodeType = CONST_T, .nodeVal= {.constVal = val}}, node), "PROBLEM WHILE CREATING NODE WITH CONST");

    $INFO("ending parsing Number from %10s", *inLine);
    return statusCode;
}

errorStatus_e GetVariable(char **inLine, binTreeNode_t **node)
{
    assert(inLine);
    assert(node);
    $INFO("starting parsing Variable from %10s", *inLine);
    errorStatus_e statusCode = OK;
    
    char buff[MAX_VAR_NAME_LEN + 2] = {};

    if ('A' < **inLine < 'Z' || 'z' < **inLine < 'z' || **inLine == '_') {
        buff[0] = **inLine;
        sscanf("%" NUM_TO_STR(MAX_VAR_NAME_LEN) "[a-zA-Z0-9_]", buff + 1);

    } else return WRIN;

    char *outLine = strdup(buff);
    RUN_COMMAND(TreeNodeCreate({.nodeType = VAR_T, .nodeVal = {.varVal = outLine}}, node), "PROBLEM WITH CRATING VAR NODE");

    $INFO("ending parsing Variable from %10s", *inLine);
    return statusCode;
}