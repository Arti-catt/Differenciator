#ifndef TREE_H
    #include "Tree.h"
#endif
#define REC_SPUSK_H

struct Unar {
    OpType type;
    const char *name;
};

struct Spusk {
    const char *buffer;
    size_t p;
    Unar *un_oper;
};

void RecursiveSpusk(Forest *tree, int file_in, const char *file_name);