#include "Tree.h"
#include "RecSpusk.h"
#include "DSL.h"

const char *file_in = "in.txt";

Node *Diff(Forest *tree, const Node *node);

int main()
{
    Forest tree = {};
    TreeInit(&tree);
    FILE *op_file = fopen(file_in, "r");

    char *string = (char *) calloc(100, sizeof(char));
    fscanf(op_file, "%s", string);
    tree.root = GetG(&tree, string);

    fclose(op_file);

    Dump(&tree, tree.root, BASE LOCAL_ARGS);
    printf("%zu\n", tree.size);

    tree.root = Diff(&tree, tree.root);
    Dump(&tree, tree.root, BASE LOCAL_ARGS);
    // printf("%zu\n", tree.size);

    TreeDestroy(&tree);
    return 0;
}

Node *Diff(Forest *tree, const Node *node)
{
    GONDON(tree)
    if (node == NULL)
        return NULL;

    switch (node->type) {
        case NUM: return _NUM(0);
        case VAR: return _NUM(1);
        case OP:  switch(node->value.op) {
            case OP_ADD: return _ADD(_DL, _DR);
            case OP_SUB: return _SUB(_DL, _DR);
            case OP_MUL: return _ADD(_MUL(_DL, _CR), _MUL(_CL, _DR));
            case OP_DIV: return _DIV(_SUB(_MUL(_DL, _CR), _MUL(_CL, _DR)), _MUL(_CR, _CR));
            default:     return NULL;
        }
        default: return NULL;
    }
}