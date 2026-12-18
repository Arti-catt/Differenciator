#include "Library.h"
#ifndef TREE_H
    #include "Tree.h"
#endif
#include "DSL.h"
#include "RecSpusk.h"

const size_t literal_size = 100;
extern const char *FILE_IN_NAME;

enum States {
    NON_FINDED = -1,
};

void SyntaxError(Spusk *data);

void   RecursiveSpusk(Forest *tree, int file_in, const char *file_name);
size_t FileSize(const char *filename);

Node *GetG(Forest *tree, Spusk *data);
Node *GetE(Forest *tree, Spusk *data);
Node *GetT(Forest *tree, Spusk *data);
Node *GetS(Forest *tree, Spusk *data);
Node *GetF(Forest *tree, Spusk *data);
Node *GetP(Forest *tree, Spusk *data);
Node *GetV(Forest *tree, Spusk *data);
Node *GetN(Forest *tree, Spusk *data);

void  SpuskInit(Spusk *data, const char *buffer);
bool CheckP(Forest *tree, Spusk *data, const char *func, int offset, int *func_type);
int   CheckFunc(Forest *tree, Spusk *data, const char *func);
Unar *CreateOperations();

Unar *CreateOperations()
{
    static Unar un_oper[number_of_unar] = {
        {OP_SIN, "sin"},
        {OP_COS, "cos"},
        {OP_TG,  "tg" },
        {OP_CTG, "ctg"},
        {OP_LN,  "ln"},
    };
    return un_oper;
}
void SyntaxError(Spusk *data)
{
    GONDON(data)

    fprintf(stderr, "Syntax %sERROR%s in file \"%s\":\n", RED, RES, FILE_IN_NAME);

    for (size_t i = 0; i < data->p; i++)
        fprintf(stderr, " ");
    fprintf(stderr, "|\n");

    for (size_t i = 0; i < data->p; i++)
        fprintf(stderr, " ");
    fprintf(stderr, "V\n");

    fprintf(stderr, "%s\n", data->buffer);
    exit(true);
}

void RecursiveSpusk(Forest *tree, int file_in, const char *file_name)
{
    GONDON(tree)
    GONDON(file_in)
    GONDON(file_name)
    size_t file_size = FileSize(file_name);

    char *buffer = (char *) calloc(file_size, sizeof(char));
    int check = read(file_in, buffer, file_size);
    GONDON(check > 0)

    Spusk data = {};
    SpuskInit(&data, buffer);
    tree->root = GetG(tree, &data);
}

void SpuskInit(Spusk *data, const char *buffer)
{
    GONDON(data)
    GONDON(buffer)

    data->buffer = buffer;
    data->p = 0;
    data->un_oper = CreateOperations();
}

size_t FileSize(const char *file_name)
{
    GONDON(file_name)

    struct stat file_info = {};
    stat(file_name, &file_info);
    return file_info.st_size;
}

Node *GetG(Forest *tree, Spusk *data)
{
    data->p = 0;
    Node *val = GetE(tree, data);
    if (data->buffer[data->p] != '$')
        SyntaxError(data);
    data->p++;
    return val;
}

Node *GetE(Forest *tree, Spusk *data)
{
    Node *val = GetT(tree, data);
    while(data->buffer[data->p] == '+' || data->buffer[data->p] == '-') {
        int op = data->buffer[data->p];
        data->p++;
        Node *val2 = GetT(tree, data);
        val = (op == '+') ? _ADD(val, val2) : _SUB(val, val2);
    }
    return val;
}

Node *GetT(Forest *tree, Spusk *data)
{
    Node *val = GetS(tree, data);
    while(data->buffer[data->p] == '*' || data->buffer[data->p] == '/') {
        int op = data->buffer[data->p];
        data->p++;
        Node *val2 = GetS(tree, data);
        val = (op == '*') ? _MUL(val, val2) : _DIV(val, val2);
    }
    return val;
}

Node *GetS(Forest *tree, Spusk *data)
{
    Node *val = GetF(tree, data);
    while (data->buffer[data->p] == '^') {
        int op = data->p;
        data->p++;
        Node *val2 = GetF(tree, data);
        val = _POW(val, val2);
    }
    return val;
}

Node *GetF(Forest *tree, Spusk *data)
{
    Node *val = NULL;
    char *func = (char *) calloc(literal_size, sizeof(char));
    GONDON(func)

    int offset = 0;
    sscanf(&data->buffer[data->p], "%[A-Za-z0-9_]%n", func, &offset);
    int func_type = 0;
    if (CheckP(tree, data, func, offset, &func_type))
        return GetP(tree, data);
    
    data->p += offset;
    if (data->buffer[data->p] == '(') {
        data->p++;
        val = GetE(tree, data);
        if (data->buffer[data->p] != ')')
            SyntaxError(data);
        data->p++;
    }
    else {
        SyntaxError(data);
    }
    return NewNode(tree, OP, (NValue) {.op = (OpType) func_type}, NULL, val);
}

bool CheckP(Forest *tree, Spusk *data, const char *func, int offset, int *func_type)
{
    if (offset != 2 && offset != 3 || isdigit(func[0]) || func[0] == '-') {    // Optimization
        return true;
    }
    *func_type = CheckFunc(tree, data, func);   // Check
    if (*func_type < 0) {
        return true;
    }
    return false;
}

int CheckFunc(Forest *tree, Spusk *data, const char *func)
{
    GONDON(tree)
    for (int i = 0; i < number_of_unar; i++) {
        // printf("name: %s, func: %s\n", data->un_oper[i].name, func);
        if (strcmp(data->un_oper[i].name, func) != 0)
            continue;
        return data->un_oper[i].type;
    }
    return NON_FINDED;
}

Node *GetP(Forest *tree, Spusk *data)
{
    Node *val = NULL;
    if (data->buffer[data->p] == '(') {
        data->p++;
        val = GetE(tree, data);
        if (data->buffer[data->p] != ')')
            SyntaxError(data);
        data->p++;
        return val;
    }
    if ('0' <= data->buffer[data->p] && data->buffer[data->p] <= '9' || data->buffer[data->p] == '-')
        return GetN(tree, data);
    if ('A' <= data->buffer[data->p] && data->buffer[data->p] <= 'Z' || 'a' <= data->buffer[data->p] && data->buffer[data->p] <= 'z' || data->buffer[data->p] == '_')
        return GetV(tree, data);

    SyntaxError(data);
    return val;
}

Node *GetV(Forest *tree, Spusk *data)
{
    Node *val = NULL;
    char *var = (char *) calloc(literal_size, sizeof(char));
    GONDON(var)
    int offset = 0;

    if ('A' <= data->buffer[data->p] && data->buffer[data->p] <= 'Z'
        || 'a' <= data->buffer[data->p] && data->buffer[data->p] <= 'z' || data->buffer[data->p] == '_') {
        sscanf(&data->buffer[data->p], "%[A-Za-z0-9_]%n", var, &offset);
        val = _VAR(var);
        data->p += (size_t) offset;
    }
    else
        SyntaxError(data);

    return val;
}

Node *GetN(Forest *tree, Spusk *data)
{
    double val = 0;
    int offset = 0;
    if (sscanf(&data->buffer[data->p], "%lg%n", &val, &offset) > 0)
        data->p += (size_t) offset;
    else
        SyntaxError(data);

    return _NUM(val);
    // while ('0' <= data->buffer[data->p] && data->buffer[data->p] <= '9') {
        // val = val * 10 + data->buffer[data->p] - '0';
        // data->p++;
    // }
    // return _NUM(val);
}