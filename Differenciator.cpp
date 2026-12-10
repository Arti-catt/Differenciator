#include "Tree.h"

int main()
{
    Forest tree = {};
    TreeInit(&tree);
    tree.root = New_OP(OP_ADD, New_NUM(10.5, NULL, NULL), New_OP(OP_MUL, New_VAR('x', NULL, NULL), New_NUM(2, NULL, NULL)));

    Dump(&tree, tree.root, BASE LOCAL_ARGS);
    TreeDestroy(&tree);
    return 0;
}

