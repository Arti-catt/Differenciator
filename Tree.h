#include "Library.h"

#define FOLDER_NAME     "DumpPictures"
#define DUMP_FILE       "TreeDump.html"
#define DOT_FILE_NAME   "Tree.dot"

#define LOCAL_PARS , const char *function, const char *file, int line
#define LOCAL_ARGS , __FUNCTION__, __FILE__, __LINE__

#define GONDON(condition)                                                               \
    if (!(condition)) {                                                                 \
        fprintf(stderr, "Function: %s, file: %s:%d\nGONDON %sHELP%s YOU\n",             \
            __FUNCTION__, __FILE__, __LINE__, RED, RES);                                \
        abort();                                                                        \
    }

const int _len_command_ = 100;
const int _word_len_    = 100;

enum Side {
    LEFT  = 0,
    RIGHT = 1,
};

enum Parametres {
    BEFORE = 0,
    AFTER  = 1,
    BASE   = 2,
};

struct ErrMessages {
    int number;
    const char *message;
};

enum NType {
    OPER,
    NUM,
    VAR,
};

enum Oper {
    ADD,
    SUB,
};

union NValue {
    double number;
    Oper op;
};

struct Tree_node_t {
    NType type;
    NValue value;
    Tree_node_t *left;
    Tree_node_t *right;
    Tree_node_t *parent;
    ssize_t      root_dist;
};

struct Forest {
    Tree_node_t *root;

    ErrMessages *err_list;
    int err;

    size_t count_pict;
    char   command[_len_command_];
    char   picture_name[_len_command_];
};

void TreeInit(Forest *tree, const char *value);

Tree_node_t *NewTNT();
void LinkRight(Forest *tree, Tree_node_t *parent, const char *value);
void LinkLeft(Forest *tree, Tree_node_t *parent, const char *value);
void Link(Tree_node_t *parent, const char *value, int mode);
void DeleteTNT(Forest *tree, Tree_node_t *node);
void TreeDestroy(Forest *tree);

void TreePrint(Forest *tree, const Tree_node_t *node, FILE *file_out);
void WritePreorder(Forest *tree);

Tree_node_t *Chitalochka_Str(Forest *tree, Tree_node_t *parent, FILE *read_file);

void Dump(Forest *tree, Tree_node_t *node, int mode LOCAL_PARS);