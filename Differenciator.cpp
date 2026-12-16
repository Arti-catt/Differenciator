#include "Tree.h"
#ifndef REC_SPUCK_H
    #include "RecSpusk.h"
#endif
#include "DSL.h"

const char *var_of_diff = "x";          // Name of variable of differentiation
const double DELT = 1e-5;

enum Signs {
    EQUAL  =  0,
    LESS   =  1,
    MORE   =  2,
};

Node *Differenciation(Forest *tree, Node *node);
Node *Diff(Forest *tree, const Node *node);

Node *VarCheck(Forest *tree, const Node *node);
Node *PowCheck(Forest *tree, const Node *node);

void TreeReduction(Forest *tree, Node *node);

void ConstantFolding(Forest *tree, Node *node, bool *finded);
void FoldExpr(Forest *tree, Node *node);
double CalcNode(Forest *tree, const Node *node);
int GetCmpSign(double a, double b);

void Simplification(Forest *tree, Node *node);
void CutNodesLeft(Forest *tree, Node *node);
void CutNodesRight(Forest *tree, Node *node);
void ReplaceToZero(Forest *tree, Node *node);

void SimplyADD(Forest *tree, Node *node);
void SimplySUB(Forest *tree, Node *node);
void SimplyMUL(Forest *tree, Node *node);
void SimplyDIV(Forest *tree, Node *node);
void SimplyPOW(Forest *tree, Node *node);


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

    TreeReduction(&tree, tree.root);
    printf("%zu\n", tree.size);
    Dump(&tree, tree.root, BASE LOCAL_ARGS);
    // bool finded1 = false;
    // ConstantFolding(&tree, tree.root, &finded1);
    // Dump(&tree, tree.root, BASE LOCAL_ARGS);
    tree.root = Differenciation(&tree, tree.root);
    printf("%zu\n", tree.size);
    Dump(&tree, tree.root, BASE LOCAL_ARGS);

    TreeReduction(&tree, tree.root);
    printf("%zu\n", tree.size);
    Dump(&tree, tree.root, BASE LOCAL_ARGS);

    TreeDestroy(&tree);
    return 0;
}

Node *Differenciation(Forest *tree, Node *node)
{
    GONDON(tree)
    GONDON(node)

    size_t old_size = tree->size;
    Node *diff_node = Diff(tree, node);
    tree->size -= old_size;
    return diff_node;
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
            default: GONDON(false);
        }
        default: GONDON(false);
    }
}

Node *VarCheck(Forest *tree, const Node *node)
{
    GONDON(tree)
    GONDON(node)

    return (strcmp(var_of_diff, node->value.var) == 0) ? _NUM(1) : _NUM(0);
}

Node *PowCheck(Forest *tree, const Node *node)  // Only like x^3
{
    GONDON(tree)
    GONDON(node)

    return _MUL(_MUL(_CR, _POW(_CL, _SUB(_CR, _NUM(1)))), _DL);
}

void TreeReduction(Forest *tree, Node *node)
{
    GONDON(tree)
    size_t old_size = 0;
    bool finded = false;

    while (old_size != tree->size) {
        old_size = tree->size;
        ConstantFolding(tree, node, &finded);
        Simplification(tree, node);
    }
}

void Simplification(Forest *tree, Node *node)
{
    GONDON(tree)
    if (node == NULL)
        return;
    if (node->type != OP || (node->left == NULL && node->right == NULL))
        return;

    Simplification(tree, node->left);
    Simplification(tree, node->right);

    switch (node->value.op) {
        case OP_ADD: SimplyADD(tree, node); return;
        case OP_SUB: SimplySUB(tree, node); return;
        case OP_MUL: SimplyMUL(tree, node); return;
        case OP_DIV: SimplyDIV(tree, node); return;
        case OP_POW: SimplyPOW(tree, node); return;
        default: return;
    }
}

void SimplyADD(Forest *tree, Node *node)
{
    GONDON(tree)
    if (node->left->type == NUM && node->left->value.number == 0) {
        CutNodesLeft(tree, node);
        return;
    }
    if (node->right->type == NUM && node->right->value.number == 0) {
        CutNodesRight(tree, node);
        return;
    }

}
void SimplySUB(Forest *tree, Node *node)
{
    GONDON(tree)
    if (node->right->type == NUM && node->right->value.number == 0)
        CutNodesRight(tree, node);
    return;
}
void SimplyMUL(Forest *tree, Node *node)
{
    GONDON(tree)
    if (node->left->type == NUM && node->left->value.number == 1) {
        CutNodesLeft(tree, node);
        return;
    }
    if (node->right->type == NUM && node->right->value.number == 1) {
        CutNodesRight(tree, node);
        return;
    }
    if (node->left->type == NUM && node->left->value.number == 0
        || node->right->type == NUM && node->right->value.number == 0) {
        ReplaceToZero(tree, node);
        return;
    }
}
void SimplyDIV(Forest *tree, Node *node)
{
    GONDON(tree)
    if (node->left->type == NUM && node->left->value.number == 0) {
        ReplaceToZero(tree, node);
        return;
    }
}

void SimplyPOW(Forest *tree, Node *node)
{
    GONDON(tree)
    if (node->right->type == NUM && node->right->value.number == 1) {
        CutNodesRight(tree, node);
        return;
    }
}

void CutNodesLeft(Forest *tree, Node *node)
{
    if (node->parent) {
        (node->parent->left == node) ? node->parent->left = node->right : node->parent->right = node->right;
        node->right->parent = node->parent;
    }
    else {
        tree->root = node->right;
        node->parent = NULL;
    }
    node->right = NULL;
    DeleteNode(tree, node);
}

void CutNodesRight(Forest *tree, Node *node)
{
    if (node->parent) {
        (node->parent->left == node) ? node->parent->left = node->left : node->parent->right = node->left;
        node->left->parent = node->parent;
    }
    else {
        tree->root = node->left;
        node->parent = NULL;
    }
    node->left = NULL;
    DeleteNode(tree, node);
}

void ReplaceToZero(Forest *tree, Node *node)
{
    GONDON(tree)
    if (node->parent) {
        if (node->parent->left == node)  {
            node->parent->left = _NUM(0);
            node->parent->left->parent = node->parent;
        }
        else {
            node->parent->right = _NUM(0);
            node->parent->right->parent = node->parent;
        }
    }
    else
        tree->root = _NUM(0);
    DeleteNode(tree, node);
}

void ConstantFolding(Forest *tree, Node *node, bool *finded)
{
    GONDON(tree)
    if (node == NULL || *finded)
        return;
    if (node->type == VAR) {
        *finded = true;
        return;
    }
    ConstantFolding(tree, node->left, finded);
    if (*finded) {
        *finded = false;
        ConstantFolding(tree, node->right, finded);
        *finded = true;
        return;
    }
    ConstantFolding(tree, node->right, finded);
    if (*finded)
        return;
    FoldExpr(tree, node);
}

void FoldExpr(Forest *tree, Node *node)
{
    GONDON(tree)
    node->value.number = CalcNode(tree, node);
    node->type = NUM;
    DeleteNode(tree, node->left);
    DeleteNode(tree, node->right);
    node->left = NULL;
    node->right = NULL;
}

double CalcNode(Forest *tree, const Node *node)
{
    double res = 0;
    switch (node->type) {
        case NUM: return node->value.number;
        case OP:  switch(node->value.op) {
            case OP_ADD: res = node->left->value.number + node->right->value.number;     break;
            case OP_SUB: res = node->left->value.number - node->right->value.number;     break;
            case OP_MUL: res = node->left->value.number * node->right->value.number;     break;
            case OP_DIV: res = node->left->value.number / node->right->value.number;     break;
            case OP_POW: res = pow(node->left->value.number, node->right->value.number); break;
            case OP_SIN: res = sin(node->right->value.number);                           break;
            case OP_COS: res = cos(node->right->value.number);                           break;
            case OP_TG:  res = tan(node->right->value.number);                           break;
            case OP_CTG: res = 1.0 / tan(node->right->value.number);                     break;
            default: GONDON(false);
            }
            break;
        default: GONDON(false);
    }
    if (GetCmpSign(res, 0) == 0)
        res = 0;
    return res;
}

int GetCmpSign(double a, double b)
{
    if (a - b > DELT)
        return MORE;
    else if (a - b < -DELT)
        return LESS;
    return EQUAL;
}