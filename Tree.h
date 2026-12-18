#include "Library.h"
#define TREE_H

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
static size_t count_pict = 0;

enum Side {
    NO_SIDE = -1,
    LEFT    =  0,
    RIGHT   =  1,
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
    OP,
    NUM,
    VAR,
};

static const int number_of_unar = 5;

enum OpType {
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,
    OP_POW,

    OP_SIN,
    OP_COS,
    OP_TG,
    OP_CTG,
    OP_LN,
};

union NValue {
    const char *var;
    double number;
    OpType op;
};

struct Node {
    NType   type;
    NValue  value;
    Node   *left;
    Node   *right;
    Node   *parent;
};

struct Forest {
    Node *root;
    size_t size;

    ErrMessages *err_list;
    int err;

    char   command[_len_command_];
    char   picture_name[_len_command_];
};

void TreeInit(Forest *tree);
void TreeCopyInit(Forest *tree, Forest *second_tree);

Node *NewNode(Forest *tree, NType type, NValue value, Node *left, Node *right);

void Link(int mode, Forest *tree, Node *parent, Node *node);
void DeleteNode(Forest *tree, Node *node);
void TreeDestroy(Forest *tree);
Node *CopyBranch(Forest *tree, Node *node);

void TreePrint(Forest *tree, const Node *node, FILE *file_out);
void WritePreorder(Forest *tree);

Node *Chitalochka(Forest *tree, Node *parent, FILE *read_file);
void Dump(Forest *tree, Node *node, int mode LOCAL_PARS);