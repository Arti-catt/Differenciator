// #define TREE_DEBUG
#define TREE_VERIFY_ON
#include "Tree.h"

#ifdef TREE_DEBUG
    #define DEBUG(...) __VA_ARGS__
#else
    #define DEBUG(...)
#endif

#define NUMBER_ERRORS 6

enum Errors {
    NON_ERR          = 0b0000000000,
    INCORRECT_SIZE   = 0b0000000001,
    INCORRECT_VALUE  = 0b0000000010,
    FATAL_ERR        = 0b0000000100,
    SYSTEM_ERR       = 0b0000001000,
    INIT_ERR         = 0b0000100000,
};

#ifdef TREE_VERIFY_ON
    #define TREE_VERIFY(mode)                                                               \
        if (TreeVerify(tree, mode LOCAL_ARGS) != NON_ERR) {                                 \
            fprintf(stderr, "Function: %s, file: %s:%d\nVERIFICATION %sERROR%s\n",          \
                __FUNCTION__, __FILE__, __LINE__, RED, RES);                                \
            return;                                                                         \
        }
#else
    #define TREE_VERIFY(mode)
#endif

ErrMessages *StructsErrCreator();

int  TreeVerify(Forest *tree, int mode LOCAL_PARS);
void RecVerify(Forest *tree, Node *node, size_t *count);
void ErrorShredder(Forest *tree);

void TreeRecPrint(Forest *tree, const Node *node, FILE *file_out);

void CommandsCreator(Forest *tree);

void SkipSymbols(FILE *read_file);

void DumpState(int mode, FILE *dump_file);

void DumpPicture(Forest *tree, Node *node);
void WriteGeneralPart(FILE *graph_file);

void NodesCreator(Forest *tree, Node *node, FILE *graph_file, size_t *index);
const char *OpToStr(Node *node);
void NodePrintGrViz(Forest *tree, Node *node, FILE *graph_file);
void CreateInvis(Node *node, FILE *graph_file, size_t *index);
void CreateLeftNode(Forest *tree, Node *node, FILE *graph_file, size_t *index);
void CreateRightNode(Forest *tree, Node *node, FILE *graph_file, size_t *index);

void AddBackgroundPicture(FILE *file_html);

void CommandsPreparation(Forest *tree);
void ClearNameEnd(char *graph_name, int symbol);

int TreeVerify(Forest *tree, int mode LOCAL_PARS)
{
    GONDON(tree)

    if (tree->root == NULL)
        tree->err += INIT_ERR;

    size_t count = 0;
    RecVerify(tree, tree->root, &count);
    if (count != tree->size) {
        tree->err += INCORRECT_SIZE;
    }

    #ifdef TREE_DEBUG
        Dump(tree, tree->root, mode, function, file, line);
    #else
        ErrorShredder(tree);
    #endif
    return tree->err;
}

void RecVerify(Forest *tree, Node *node, size_t *count)
{
    GONDON(tree)
    if (node == NULL)
        return;

    (*count)++;
    RecVerify(tree, node->left, count);
    RecVerify(tree, node->right, count);
}

void ErrorShredder(Forest *tree)
{
    GONDON(tree)

    if (tree->err == NON_ERR) {
        #ifdef TREE_DEBUG
            fprintf(dump_file, "<span style=\"color: lime;\">%s</span>\n", tree->err_list[0].message);
        #endif
        return;
    }
    for (int i = 0; i < NUMBER_ERRORS; i++) {
        if (tree->err & tree->err_list[i].number) {
            #ifdef TREE_DEBUG
                fprintf(dump_file, "<span style=\"color: red;\">%s</span>\n", tree->err_list[i].message);
            #else
                fprintf(stderr, "%s%s%s\n", RED, tree->err_list[i].message, RES);
            #endif
        }
    }
    return;
}

void TreeInit(Forest *tree)
{
    GONDON(tree)

    tree->err_list = StructsErrCreator();
    CommandsCreator(tree);
}

void TreeCopyInit(Forest *tree, Forest *second_tree)
{
    GONDON(second_tree)
    TreeInit(second_tree);
    second_tree->size = tree->size;
}

Node *NewNode(Forest *tree, NType type, NValue value, Node *left, Node *right)
{
    Node *node = (Node *) calloc(1, sizeof(Node));
    GONDON(node)

    node->type  = type;
    node->value = value;
    node->left  = left;
    node->right = right;
    if (left)
        node->left->parent = node;
    if (right)
        node->right->parent = node;
    tree->size++;

    return node;
}

void DeleteNode(Forest *tree, Node *node)
{
    GONDON(tree)
    if (node == NULL)
        return;

    DeleteNode(tree, node->left);
    DeleteNode(tree, node->right);
    // if (node->parent)
        // (node->parent->left == node) ? node->parent->left = NULL : node->parent->right = NULL;
    memset(node, 0, sizeof(Node));
    free(node);
    tree->size--;
    // if (tree->root) Dump(tree, tree->root, AFTER LOCAL_ARGS);
}

Node *CopyBranch(Forest *tree, Node *node)
{
    GONDON(tree)
    if (node == NULL)
        return NULL;
    Node *left  = CopyBranch(tree, node->left);
    Node *right = CopyBranch(tree, node->right);
    return NewNode(tree, node->type, node->value, left, right);
}

void TreePrint(Forest *tree, const Node *node, FILE *file_out)
{
    GONDON(tree)
    GONDON(node)
    if (tree->err)
        return;

    TREE_VERIFY(BEFORE)
    TreeRecPrint(tree, node, file_out);
    fprintf(file_out, "\n");
    TREE_VERIFY(AFTER)
}

void TreeRecPrint(Forest *tree, const Node *node, FILE *file_out)
{
    GONDON(tree)
    GONDON(file_out)
    GONDON(node)

    switch(node->type) {
        case OP:  fprintf(file_out, "(%d", node->value.op);      break; // TODO: think about
        case NUM: fprintf(file_out, "(%lg", node->value.number); break;
        case VAR: fprintf(file_out, "(%s", node->value.var);     break;
        default:  tree->err += FATAL_ERR;                       return;
    }
    if (node->left)
        TreeRecPrint(tree, node->left, file_out);
    else
        fprintf(file_out, " # ");

    if (node->right)
        TreeRecPrint(tree, node->right, file_out);
    else
        fprintf(file_out, " # ");

    fprintf(file_out, ")");
}

void TreeDestroy(Forest *tree)
{
    GONDON(tree)
    if (tree->err)
        return;

    TREE_VERIFY(BEFORE)
    
    DeleteNode(tree, tree->root);
    memset(tree, 0, sizeof(Forest));
    tree = NULL;
}

// Node *Chitalochka(Forest *tree, Node *parent, FILE *read_file)
// {
    // GONDON(tree) GONDON(read_file)
    // 
    // static char collocation[_word_len_] = {};
    // char symbol = fgetc(read_file);
// 
    // if (symbol != '(')
        // return NULL;
    // 
    // fscanf(read_file, "%[^() \t\n]", collocation);
// 
    // Node *node = NULL;
    // if (isdigit(collocation[0])) 
        // node = New_NUM(strtod(collocation))
    // node->parent = parent;
// 
    // (parent == NULL) ? : node->root_dist = parent->root_dist + 1;
    // 
    // node->value.str_name = strdup(collocation);
    // printf("%p\n", node->value);
    // node->left  = Chitalochka(tree, node, read_file);
    // node->right = Chitalochka(tree, node, read_file);
    // SkipSymbols(read_file);
// 
    // return node;
    // }
    // 
    // SkipSymbols(read_file);
    // return NULL;
// }

void SkipSymbols(FILE *read_file)
{
    GONDON(read_file)

    int symbol = 0;
    symbol = fgetc(read_file);

    while (symbol != ' ' && symbol != ')' && symbol != EOF)
        symbol = fgetc(read_file);
}

ErrMessages *StructsErrCreator()
{
    static ErrMessages err_list[NUMBER_ERRORS] = {
        {NON_ERR,         "Errcode = 0, non errors in program"       },
        {INCORRECT_SIZE,  "Incorrect size of the tree"               },
        {INCORRECT_VALUE, "Incorrect value in the node"              },
        {FATAL_ERR,       "Exotic error like problem in switch"      },
        {SYSTEM_ERR,      "Function system worked incorrect"         },
        {INIT_ERR,        "Error in the root node"                   },
    };
    return err_list;
}

////////////////////////////////////////////////////////////////////////////

void Dump(Forest *tree, Node *node, int mode LOCAL_PARS)     // Work with HTML file
{
    GONDON(tree)
    GONDON(node)

    static char dump_mode[2] = "w";
    FILE *dump_file = fopen(DUMP_FILE, dump_mode);

    AddBackgroundPicture(dump_file);
    fprintf(dump_file,
        "<h1>Dumping_Tree<img src=\"https://magnotek.ru/wp-content/uploads/2018/07/g0R5.gif\" width=\"20\"></h1>\n"
        "<p>"
        "<pre style=\"font-size: 24px;\">"
        "<span style=\"color: gold;\">File: %s, line: %d\n"
        "Function: <span style=\"font-weight: bold;\">%s</span>",
        file, line, function
    );
    DumpState(mode, dump_file);
    ErrorShredder(tree);
    DumpPicture(tree, node);

    fprintf(dump_file,
        "\n"
        "<span style=\"font-weight: bold;\">__GRAPHIC_DUMP__</span>\n"
        "</pre>"
        "</p>\n"
        "<div style=\"text-align: center;\"><img src=\"/home/solo/Documents/GitHub/Differenciator/%s/%s\"></div>\n\n",
        FOLDER_NAME, tree->picture_name
    );
    fclose(dump_file);
    dump_mode[0] = 'a';
}

void DumpState(int mode, FILE *dump_file)
{
    switch(mode) {
        case BEFORE:
            fprintf(dump_file, "(BEFORE)"); break;
        case AFTER:
            fprintf(dump_file, "(AFTER)");  break;
        default: break;
    }
    fprintf(dump_file, "</span>\n");
}

void DumpPicture(Forest *tree, Node *node)     // Work with DOT file
{
    GONDON(tree)
    GONDON(node)
    static int open_check = mkdir(FOLDER_NAME, 0777);

    FILE *graph_file = fopen(DOT_FILE_NAME, "w");
    GONDON(graph_file)
    // Write in the html file
    WriteGeneralPart(graph_file);
    size_t index = 0;
    NodesCreator(tree, node, graph_file, &index);
    fprintf(graph_file, "}");

    fclose(graph_file);

    CommandsPreparation(tree);
    system(tree->command);
}

void WriteGeneralPart(FILE *graph_file)
{
    GONDON(graph_file)

    fprintf(graph_file,
        "digraph G {\n"
        // "\tnodesep = \"0.25\";\n"
        "\tbgcolor = \"transparent\";\n"  // transparent
        "\tnode [bos = rounded, color = darkred, style = filled, fillcolor = darkorange];\n"
        "\tedge [penwidth = 2];\n"
    );
    fprintf(graph_file, "\n");
}

const char *OpToStr(Node *node)
{
    GONDON(node)

    switch (node->value.op) {
        case OP_ADD: return "ADD";
        case OP_SUB: return "SUB";
        case OP_MUL: return "MUL";
        case OP_DIV: return "DIV";
        case OP_POW: return "POW";
        case OP_SIN: return "SIN";
        case OP_COS: return "COS";
        case OP_TG:  return "TG";
        case OP_CTG: return "CTG";
        case OP_LN:  return "LN"; 
        default:     return NULL;
    }
}

void NodePrintGrViz(Forest *tree, Node *node, FILE *graph_file)
{
    GONDON(tree)
    GONDON(graph_file)
    fprintf(graph_file, "\tnode_%p ", node);

    switch (node->type) {
        case OP:
            fprintf(graph_file, "[fillcolor = orchid; label = \"%s\"];", OpToStr(node));
            break;
        case NUM:
            fprintf(graph_file, "[fillcolor = darkorange; label = \"%lg\"];", node->value.number);
            break;
        case VAR:
            fprintf(graph_file, "[fillcolor = turquoise; label = \"%s\"];", node->value.var);
            break;
    }
    // fprintf(graph_file, " | {%s | %s}}\"];\n",
            // (node->left) ? "left" : "(nil)", (node->right) ? "right" : "(nil)");
}

void NodesCreator(Forest *tree, Node *node, FILE *graph_file, size_t *index)
{
    GONDON(tree)
    GONDON(graph_file)
    GONDON(index)

    if (*index == 0)
        NodePrintGrViz(tree, node, graph_file);
    if (node->left) {
        CreateLeftNode(tree, node, graph_file, index);
        NodesCreator(tree, node->left, graph_file, index);
    }
    if (node->right) {
        CreateRightNode(tree, node, graph_file, index);
        NodesCreator(tree, node->right, graph_file, index);
    }
}

void CreateLeftNode(Forest *tree, Node *node, FILE *graph_file, size_t *index)
{
    GONDON(tree) GONDON(node) GONDON(graph_file) GONDON(index)

    NodePrintGrViz(tree, node->left, graph_file);
    fprintf(graph_file, "\tnode_%p -> node_%p [color = green];\n\n", node, node->left);
    // CreateInvis(node, graph_file, index);
}

void CreateRightNode(Forest *tree, Node *node, FILE *graph_file, size_t *index)
{
    GONDON(tree) GONDON(node) GONDON(graph_file) GONDON(index)

    // if (node->left == NULL)
        // CreateInvis(node, graph_file, index);

    NodePrintGrViz(tree, node->right, graph_file);
    fprintf(graph_file, "\tnode_%p -> node_%p [color = green];\n\n", node, node->right);
}

void CreateInvis(Node *node, FILE *graph_file, size_t *index)
{
    ++(*index);
    fprintf(graph_file,
        "\tn_%zu [style = invis];\n"
        "\tnode_%p -> n_%zu;\n\n",
        *index, node, *index);
}

void CommandsCreator(Forest *tree)
{
    GONDON(tree)

    strncpy(tree->command, "/usr/bin/dot -Tpng ", strlen("/usr/bin/dot -Tpng ") + 1);
    strncat(tree->command, DOT_FILE_NAME, strlen(DOT_FILE_NAME) + 1);
    strncat(tree->command, " -o ", 5);
    strncat(tree->command, FOLDER_NAME, strlen(FOLDER_NAME) + 1);
    strncat(tree->command, "/", 2);
}

void CommandsPreparation(Forest *tree)
{
    GONDON(tree)

    ClearNameEnd(tree->command, '/');
    snprintf(tree->picture_name, _len_command_, "graph%zu.png", count_pict);
    strncat(tree->command, tree->picture_name, strlen(tree->picture_name));

    count_pict++;
}

void ClearNameEnd(char *graph_name, int symbol)
{
    if (graph_name == NULL)
        return;
    char *letter = strrchr(graph_name, symbol);
    letter++;

    while (*letter != '\0')
        *(letter++) = 0;
}

void AddBackgroundPicture(FILE *file_html)
{
    GONDON(file_html)
    
    // static int non_first = false;
    // if (non_first)
        // return;

    fprintf(file_html, "<body style =\"background-color: black; color: white;\">\n");
    // non_first = true;
}
