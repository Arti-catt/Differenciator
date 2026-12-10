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
    OP,
    NUM,
    VAR,
};

enum OpType {
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,
};

union NValue {
    char var;
    double number;
    OpType op;
};

struct Node {
    NType   type;
    NValue  value;
    Node   *left;
    Node   *right;
    ssize_t root_dist;
};

struct Forest {
    Node *root;
    size_t size;

    ErrMessages *err_list;
    int err;

    size_t count_pict;
    char   command[_len_command_];
    char   picture_name[_len_command_];
};

void TreeInit(Forest *tree);

Node *NewNode(NType type, NValue value, Node *left, Node *right);
Node *New_OP(OpType op, Node *left, Node *right);
Node *New_NUM(double num, Node *left, Node *right);
Node *New_VAR(char var, Node *left, Node *right);

void Link(int mode, Forest *tree, Node *parent, Node *node);
void DeleteNode(Forest *tree, Node *node);
void TreeDestroy(Forest *tree);

void TreePrint(Forest *tree, const Node *node, FILE *file_out);
void WritePreorder(Forest *tree);

Node *Chitalochka(Forest *tree, Node *parent, FILE *read_file);

void Dump(Forest *tree, Node *node, int mode LOCAL_PARS);