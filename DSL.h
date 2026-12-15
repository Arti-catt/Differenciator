#include <stdio.h>

#define _NUM(num)         NewNode(tree, NUM, (NValue) {.number = num}, NULL, NULL)
#define _VAR(name)        NewNode(tree, VAR, (NValue) {.var = name}, NULL, NULL)
#define _ADD(left, right) NewNode(tree, OP, (NValue) {.op = OP_ADD}, left, right)
#define _SUB(left, right) NewNode(tree, OP, (NValue) {.op = OP_SUB}, left, right)
#define _MUL(left, right) NewNode(tree, OP, (NValue) {.op = OP_MUL}, left, right)
#define _DIV(left, right) NewNode(tree, OP, (NValue) {.op = OP_DIV}, left, right)
#define _POW(left, right) NewNode(tree, OP, (NValue) {.op = OP_POW}, left, right)
#define _SIN(right)       NewNode(tree, OP, (NValue) {.op = OP_SIN}, NULL, right)
#define _COS(right)       NewNode(tree, OP, (NValue) {.op = OP_COS}, NULL, right)
#define _TG(right)        NewNode(tree, OP, (NValue) {.op = OP_TG}, NULL, right)
#define _CTG(right)       NewNode(tree, OP, (NValue) {.op = OP_CTG}, NULL, right)

#define _DL Diff(tree, node->left)
#define _DR Diff(tree, node->right)
#define _CL CopyBranch(tree, node->left)
#define _CR CopyBranch(tree, node->right)
