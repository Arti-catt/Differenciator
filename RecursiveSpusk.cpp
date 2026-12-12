#include "Library.h"
#ifndef TREE_H
    #include "Tree.h"
#endif
#include "DSL.h"

char *s = {};
int p = 0;

Node *GetG(Forest *tree, char *string);
Node *GetE(Forest *tree);
Node *GetT(Forest *tree);
Node *GetP(Forest *tree);
Node *GetN(Forest *tree);

Node *GetG(Forest *tree, char *string)
{
    p = 0;
    s = string;
    Node *val = GetE(tree);
    assert(s[p] == '$');
    p++;
    return val;
}

Node *GetE(Forest *tree)
{
    Node *val = GetT(tree);
    while(s[p] == '+' || s[p] == '-') {
        int op = s[p];
        p++;
        Node *val2 = GetT(tree);
        if (op == '+')
            val = _ADD(val, val2);
        else
            val = _SUB(val, val2);
    }
    return val;
}

Node *GetT(Forest *tree)
{
    Node *val = GetP(tree);
    while(s[p] == '*' || s[p] == '/') {
        int op = s[p];
        p++;
        Node *val2 = GetP(tree);
        if (op == '*')
            val = _MUL(val, val2);
        else
            val = _DIV(val, val2);
    }
    return val;
}

Node *GetP(Forest *tree)
{
    Node *val = NULL;
    if (s[p] == '(') {
        p++;
        val = GetE(tree);
        assert(s[p] == ')');
        p++;
        return val;
    }
    return GetN(tree);
}

Node *GetN(Forest *tree)
{
    double val = 0;
    while ('0' <= s[p] && s[p] <= '9') {
        val = val * 10 + s[p] - '0';
        p++;
    }
    return _NUM(val);
}