#include <stdio.h>

#define _NUM(num) NewNode(tree, NUM, (NValue) {.number = num}, NULL, NULL)
#define _ADD(left, right) NewNode(tree, OP, (NValue) {.op = OP_ADD}, left, right)
#define _SUB(left, right) NewNode(tree, OP, (NValue) {.op = OP_SUB}, left, right)
#define _MUL(left, right) NewNode(tree, OP, (NValue) {.op = OP_MUL}, left, right)
#define _DIV(left, right) NewNode(tree, OP, (NValue) {.op = OP_DIV}, left, right)

#define _DL Diff(tree, node->left)
#define _DR Diff(tree, node->right)
#define _CL CopyBranch(tree, node->left)
#define _CR CopyBranch(tree, node->right)
