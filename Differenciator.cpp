#include "Tree.h"
#ifndef REC_SPUCK_H
    #include "RecSpusk.h"
#endif
#include "DSL.h"

const char *var_of_diff = "x";          // Name of variable of differentiation

Node *Differenciation(Forest *tree, Node *node);
Node *Diff(Forest *tree, const Node *node);

Node *VarCheck(Forest *tree, const Node *node);
Node *PowCheck(Forest *tree, const Node *node);

int main()
{
    Forest tree = {};
    TreeInit(&tree);
    int file_in = open(file_in_name, O_RDONLY, 0);
    GONDON(file_in > 0)

    RecursiveSpusk(&tree, file_in, file_in_name);
    close(file_in);

    Dump(&tree, tree.root, BASE LOCAL_ARGS);
    printf("%zu\n", tree.size);

    tree.root = Differenciation(&tree, tree.root);
    printf("%zu\n", tree.size);
    Dump(&tree, tree.root, BASE LOCAL_ARGS);
    // printf("%zu\n", tree.size);
    TreeDestroy(&tree);
    return 0;
}

Node *Differenciation(Forest *tree, Node *node)
{
    GONDON(tree)
    GONDON(node)

    size_t old_size = tree->size;
    node = Diff(tree, node);
    tree->size -= old_size;
    return node;
}

Node *Diff(Forest *tree, const Node *node)
{
    GONDON(tree)
    if (node == NULL)
        return NULL;

    switch (node->type) {
        case NUM: return _NUM(0);
        case VAR: return VarCheck(tree, node);
        case OP:  switch(node->value.op) {
            case OP_ADD: return _ADD(_DL, _DR);
            case OP_SUB: return _SUB(_DL, _DR);
            case OP_MUL: return _ADD(_MUL(_DL, _CR), _MUL(_CL, _DR));
            case OP_DIV: return _DIV(_SUB(_MUL(_DL, _CR), _MUL(_CL, _DR)), _POW(_CR, _NUM(2)));
            case OP_POW: return  PowCheck(tree, node);
            case OP_SIN: return _MUL(_COS(_CR), _DR);
            case OP_COS: return _MUL(_NUM(-1), _MUL(_SIN(_CR), _DR));
            case OP_TG:  return _MUL(_DIV(_NUM(1), _POW(_COS(_CR), _NUM(2))), _DR);
            case OP_CTG: return _MUL(_NUM(-1), _MUL(_DIV(_NUM(1), _POW(_SIN(_CR), _NUM(2))), _DR));

            default:     return NULL;
        }
        default: return NULL;
    }
}

Node *VarCheck(Forest *tree, const Node *node)
{
    GONDON(tree)
    GONDON(node)

    return (strcmp(var_of_diff, node->value.var) == 0) ? _NUM(1) : _NUM(0);
}

Node *PowCheck(Forest *tree, const Node *node)  // Only x^3
{
    GONDON(tree)
    GONDON(node)

    return _MUL(_MUL(_CR, _POW(_CL, _SUB(_CR, _NUM(1)))), _DL);
}