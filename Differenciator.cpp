#include "Tree.h"
#ifndef REC_SPUCK_H
    #include "RecSpusk.h"
#endif
#include "DSL.h"

const char *VAR_OF_DIFF = "x";          // Name of variable of differentiation
const double DELT = 1e-5;

const char *TEX_NAME = "TexDump.tex";   // Name of file.tex for TexDump
const char *FILE_IN_NAME = "test.txt";    // Name of file for RecursiveSpusk

FILE *file_tex = NULL;
#define PR_TEX(...) fprintf(file_tex, __VA_ARGS__)

enum TexState {
    TEX_ON,
    TEX_OFF,
};

enum Signs {
    EQUAL  =  0,
    LESS   =  1,
    MORE   =  2,
};

enum DoubleMul {
    LL,
    LR,
    RL,
    RR
};

Node *Differenciation(Forest *tree, Node *node);
Node *Diff(Forest *tree, Node *node);

Node *VarCheck(Forest *tree, const Node *node);
Node *PowCheck(Forest *tree, const Node *node);

void TreeReduction(Forest *tree);

void ConstantFolding(Forest *tree, Node *node, bool *finded);
void FoldExpr(Forest *tree, Node *node);
double CalcNode(Forest *tree, const Node *node);
int GetCmpSign(double a, double b);

void Simplification(Forest *tree, Node *node);
void CutNodesLeft(Forest *tree, Node *node, int mode);
void CutNodesRight(Forest *tree, Node *node, int mode);
void ReplaceToZero(Forest *tree, Node *node);

void SimplyADD(Forest *tree, Node *node);
void SimplySUB(Forest *tree, Node *node);
void SimplyMUL(Forest *tree, Node *node);
void SimplyDIV(Forest *tree, Node *node);
void SimplyPOW(Forest *tree, Node *node);

void SimplyCoefs(Forest *tree, Node *node, Node *mul_node, Node *mul_place);
void CalcCoefs(Forest *tree, Node *node, Node *mul_node, Node *mul_place, int mode);

void OpenTex();
void PrepareTex();

void DropDerivExprTex(Forest *tree, Node *node, const char *text);
void DropExprTex(Forest *tree, Node *node, const char *text);
void RecDrop(Forest *tree, Node *node);
void DropLeft(Forest *tree, Node *node);
void DropLeftParentheses(Forest *tree, Node *node);
void DropRight(Forest *tree, Node *node);
void DropRightParentheses(Forest *tree, Node *node);
void DropBeginEqTex(Forest *tree, Node *node);
void DropEndEqTex(Forest *tree, Node *node);

void PrSectionTex(const char *text);

void FinishTex();
void CloseTex();

const char **CreatePhrasesEq(int *number);
const char **CreatePhrasesExpr(int *number);

int main()
{
    Forest tree = {};
    TreeInit(&tree);

    OpenTex();
    PrepareTex();

    int file_in = open(FILE_IN_NAME, O_RDONLY, 0);
    GONDON(file_in > 0)

    RecursiveSpusk(&tree, file_in, FILE_IN_NAME);
    close(file_in);

    Dump(&tree, tree.root, BASE LOCAL_ARGS);
    printf("%zu\n", tree.size);
    DropDerivExprTex(&tree, tree.root, "Ha повестке дня следующее выражение:");

    PrSectionTex("Предварительные тёрки");
    TreeReduction(&tree);
    printf("%zu\n", tree.size);
    Dump(&tree, tree.root, BASE LOCAL_ARGS);
    PrSectionTex("A-ля дифференцирование");
    tree.root = Differenciation(&tree, tree.root);
    printf("%zu\n", tree.size);
    Dump(&tree, tree.root, BASE LOCAL_ARGS);
    PrSectionTex("Упрощение и окончание");
    TreeReduction(&tree);
    printf("%zu\n", tree.size);
    Dump(&tree, tree.root, BASE LOCAL_ARGS);

    FinishTex();
    CloseTex();
    TreeDestroy(&tree);
    return 0;
}

void OpenTex()
{
    file_tex = fopen(TEX_NAME, "w");
    GONDON(file_tex)
}

void PrepareTex()
{
    if (file_tex == NULL)
        return;
    PR_TEX(
    "\\documentclass{report}\n"
    "\\usepackage[utf8]{inputenc}\n"
    "\\usepackage[T2A]{fontenc}\n"
    "\\usepackage[russian]{babel}\n"
    "\\usepackage{graphicx}\n"
    "\\usepackage{amsmath}\n"
    "\\usepackage[left=1.5cm, right=1.5cm, top=3cm, bottom=3cm]{geometry}\n\n"


    "\\title{Перед вами \\textbf{\\LaTeX{}} Dump\\\\(Дифференциатор)}\n"
    "\\author{от Кошкина Артёма\\thanks{Спасибо Деду, Продве, PT и Полторашке}}\n"
    "\\date{Выполнен \\today}\n"
    "\\graphicspath{{/home/solo/Documents/GitHub/Differenciator}}\n\n"

    "\\begin{document}\n\n"
    "\\begin{figure}\n"
    "\t\\includegraphics{meme1}\n"
    "\t\\centering\n"
    "\\end{figure}\n"
    "\\maketitle\n"
    "\\newpage\n\n"
    "\\chapter{Производим вычисление производной}\n");
}

void PrSectionTex(const char *text)
{
    if (file_tex == NULL)
        return;
    PR_TEX("\\section{%s}\n", text);
}

void DropDerivExprTex(Forest *tree, Node *node, const char *text)
{
    if (file_tex == NULL)
        return;
    if (text)
        PR_TEX("%s\n", text);
    PR_TEX(
    "\\[\\left(");
    RecDrop(tree, node);
    PR_TEX(
    "\\right)'\\]\n");
}

void DropExprTex(Forest *tree, Node *node, const char *text)
{
    if (file_tex == NULL)
        return;
    static int number_of_phrases = 0;
    static const char **list_with_phrases = CreatePhrasesExpr(&number_of_phrases);
    int numer = random() % number_of_phrases;
    if (text)
        PR_TEX("%s\n", text);
    else
        PR_TEX("%s\n", list_with_phrases[numer]);

    if (node == NULL)
        return;
    PR_TEX(
    "\\[");
    RecDrop(tree, node);
    PR_TEX(
    "\\]\n");
}

void RecDrop(Forest *tree, Node *node)
{
    if (node == NULL)
        return;
    switch (node->type) {
        case VAR: PR_TEX("%s", node->value.var); return;
        case NUM: PR_TEX(GetCmpSign(node->value.number, 0) == LESS ? "(%lg)" : "%lg", node->value.number); return;
        case OP: switch (node->value.op) {
            case OP_ADD: RecDrop(tree, node->left); PR_TEX("+"); RecDrop(tree, node->right); return;
            case OP_SUB: RecDrop(tree, node->left); PR_TEX("-"); RecDrop(tree, node->right); return;
            case OP_MUL: DropLeft(tree, node); PR_TEX("*"); DropRight(tree, node); return;
            case OP_DIV: PR_TEX("\\frac{"); RecDrop(tree, node->left); PR_TEX("}{"); RecDrop(tree, node->right); PR_TEX("}"); return;
            case OP_POW: DropLeft(tree, node); PR_TEX("^"); PR_TEX("{"); RecDrop(tree, node->right); PR_TEX("}"); return;

            case OP_SIN: PR_TEX("\\sin"); DropRightParentheses(tree, node); return;
            case OP_COS: PR_TEX("\\cos"); DropRightParentheses(tree, node); return;
            case OP_TG:  PR_TEX("\\tg");  DropRightParentheses(tree, node); return;
            case OP_CTG: PR_TEX("\\ctg"); DropRightParentheses(tree, node); return;
            default: return;
        }; return;
        default: return;
    }
}

void DropLeft(Forest *tree, Node *node)
{
    if (node->value.op == OP_POW && (_ISSIN(node->left) || _ISCOS(node->left) || _ISTG(node->left) || _ISCTG(node->left))) {
        DropLeftParentheses(tree, node);
        return;
    }
    if (_ISADD(node->left) || _ISSUB(node->left)) {
        DropLeftParentheses(tree, node);
        return;
    }
    RecDrop(tree, node->left);
}

void DropRight(Forest *tree, Node *node)
{
    if (_ISADD(node->right) || _ISSUB(node->right)) {
        DropRightParentheses(tree, node);
        return;
    }
    RecDrop(tree, node->right);
}

void DropLeftParentheses(Forest *tree, Node *node)
{
    PR_TEX("\\left("); RecDrop(tree, node->left); PR_TEX("\\right)");
}

void DropRightParentheses(Forest *tree, Node *node)
{
    PR_TEX("\\left("); RecDrop(tree, node->right); PR_TEX("\\right)");
}

void DropBeginEqTex(Forest *tree, Node *node)
{
    if (file_tex == NULL)
        return;
    static int number_of_phrases = 0;
    static const char **list_of_phrases = CreatePhrasesEq(&number_of_phrases);
    int numer = random() % number_of_phrases;
    PR_TEX("%s\n", list_of_phrases[numer]);
    PR_TEX(
    "\\[");
    RecDrop(tree, node);
}

const char **CreatePhrasesEq(int *number)
{
    static const char *list[] = {
        "Каждый легко может обнаружить:",
        "Самое очевидное из самых очевидных преобразований:",
        "Думаю, тут даже в глаза не надо долбиться:",
        "Не надо быть гениальным математиком для осознания этого факта:",
        "Даже считая эту производную в 5 часов утра, легко обнаружишь:",
        "Вряд ли вызовет трудности такой шаг:",
        "Даже первоклассник сможет так упростить:",
        "Всё гениальное просто, как это преобразование:"
    };
    *number = sizeof(list) / sizeof(list[0]);
    return list;
}

const char **CreatePhrasesExpr(int *number)
{
    static const char *list[] = {
        "Вот что мы имеем:",
        "Вот кого мы имеем:",
        "Получается, остаётся обработать вот это выражение:",
        "Вот к чему мы пришли:",
        "Осталось всего немного упростить эту хрень:",
        "Осталось чуть-чуть, нужно лишь терпения размером с это выражение:",
        "Не вижу трудностей в дальнейшем упрощении этого чуда:",
        "Ну тут уже цветочки остались:",
        "Виталя уже выпил после вычислений этого крокодильчика:",
        "Совсем немного, и можно будет поспать после того, как досчитаем это:",
        "Спасибо всем, кто дотерпел до этого выражения:"
    };
    *number = sizeof(list) / sizeof(list[0]);
    return list;
}

void DropEndEqTex(Forest *tree, Node *node)
{
    if (file_tex == NULL)
        return;
    PR_TEX(
    "=");
    RecDrop(tree, node);
    PR_TEX(
    "\\]\n");
}

void FinishTex()
{
    if (file_tex == NULL)
        return;
    PR_TEX(
    "\\end{document}\n");
}

void CloseTex()
{
    if (file_tex == NULL)
        return;
    fclose(file_tex);
}

Node *Differenciation(Forest *tree, Node *node)
{
    GONDON(tree)
    GONDON(node)

    size_t old_size = tree->size;
    Node *diff_node = Diff(tree, node);
    tree->size -= old_size;
    return diff_node;
}

Node *Diff(Forest *tree, Node *node)
{
    GONDON(tree)
    if (node == NULL)
        return NULL;
    switch (node->type) {
        case NUM: return _NUM(0);
        case VAR: return VarCheck(tree, node);
        case OP:  switch(node->value.op) {
            case OP_ADD: return _ADD(_DL, _DR);
            case OP_SUB: return _SUB(_DL, _DR);
            case OP_MUL: return _ADD(_MUL(_DL, _CR), _MUL(_CL, _DR));
            case OP_DIV: return _DIV(_SUB(_MUL(_DL, _CR), _MUL(_CL, _DR)), _POW(_CR, _NUM(2)));
            case OP_POW: return  PowCheck(tree, node);
            case OP_SIN: return _MUL(_COS(_CR), _DR);
            case OP_COS: return _MUL(_NUM(-1), _MUL(_SIN(_CR), _DR));
            case OP_TG:  return _MUL(_DIV(_NUM(1), _POW(_COS(_CR), _NUM(2))), _DR);
            case OP_CTG: return _MUL(_NUM(-1), _MUL(_DIV(_NUM(1), _POW(_SIN(_CR), _NUM(2))), _DR));
            default: GONDON(false);
        } break;
        default: GONDON(false);
    }
}

Node *VarCheck(Forest *tree, const Node *node)
{
    GONDON(tree)
    GONDON(node)

    return (strcmp(VAR_OF_DIFF, node->value.var) == 0) ? _NUM(1) : _NUM(0);
}

Node *PowCheck(Forest *tree, const Node *node)  // Only like x^3
{
    GONDON(tree)
    GONDON(node)

    return _MUL(_MUL(_CR, _POW(_CL, _SUB(_CR, _NUM(1)))), _DL);
}

void TreeReduction(Forest *tree)
{
    GONDON(tree)
    size_t old_size = 0;
    bool finded = false;

    int count = 0;
    while (old_size != tree->size) {
        old_size = tree->size;
        ConstantFolding(tree, tree->root, &finded);
        Simplification(tree, tree->root);
        SimplyCoefs(tree, tree->root, NULL, NULL);
        count++;
    }
    if (count == 1) {
        PR_TEX("Пффф, ну тут видно, что даже упрощать не надо. Как говорится, легчайшее для величайшего.\n");
        return;
    }
    DropExprTex(tree, tree->root, "Итоговое выражение:");
}

void SimplyCoefs(Forest *tree, Node *node, Node *mul_node, Node *mul_place)
{
    GONDON(tree)
    if (node == NULL)
        return;
    if (!_ISMUL(node) || node == tree->root) {
        SimplyCoefs(tree, node->left, NULL, NULL);
        SimplyCoefs(tree, node->right, NULL, NULL);
        return;
    }
    Node *new_node = node->parent ? node->parent : tree->root;
    int side = node->parent->left == node ? LEFT : RIGHT;
    if (_ISNUM(node->left) && mul_node) {
        CalcCoefs(tree, node, mul_node, mul_place, LEFT);
        SimplyCoefs(tree, side == LEFT ? new_node->left : new_node->right, mul_node, mul_place);
        return;
    }
    if (_ISNUM(node->right) && mul_node) {
        CalcCoefs(tree, node, mul_node, mul_place, RIGHT);
        SimplyCoefs(tree, side == LEFT ? new_node->left : new_node->right, mul_node, mul_place);
        return;
    }
    if (_ISNUM(node->left)) {
        mul_node = node;
        mul_place = node->left;
    }
    else if (_ISNUM(node->right)) {
        mul_node = node;
        mul_place = node->right;
    }
    SimplyCoefs(tree, node->left, mul_node, mul_place);
    SimplyCoefs(tree, node->right, mul_node, mul_place);
}

void CalcCoefs(Forest *tree, Node *node, Node *mul_node, Node *mul_place, int mode)
{
    GONDON(tree)
    DropExprTex(tree, tree->root, NULL);
    DropBeginEqTex(tree, mul_node);
    mul_place->value.number *= (mode == LEFT ? node->left->value.number : node->right->value.number);
    CutNodesRight(tree, node, TEX_OFF);
    DropEndEqTex(tree, mul_node);
}

void Simplification(Forest *tree, Node *node)
{
    GONDON(tree)
    if (node == NULL)
        return;
    if (node->type != OP || (node->left == NULL && node->right == NULL))
        return;

    switch (node->value.op) {
        case OP_ADD: SimplyADD(tree, node); break;
        case OP_SUB: SimplySUB(tree, node); break;
        case OP_MUL: SimplyMUL(tree, node); break;
        case OP_DIV: SimplyDIV(tree, node); break;
        case OP_POW: SimplyPOW(tree, node); break;
        default: break;
    }
    Simplification(tree, node->left);
    Simplification(tree, node->right);
}

void SimplyADD(Forest *tree, Node *node)
{
    GONDON(tree)
    if (_ISZERO(node->left)) {
        CutNodesLeft(tree, node, TEX_ON);
        return;
    }
    if (_ISZERO(node->right)) {
        CutNodesRight(tree, node, TEX_ON);
        return;
    }

}
void SimplySUB(Forest *tree, Node *node)
{
    GONDON(tree)
    if (_ISZERO(node->right))
        CutNodesRight(tree, node, TEX_ON);
    return;
}
void SimplyMUL(Forest *tree, Node *node)
{
    GONDON(tree)

    if (_ISONE(node->left)) {
        CutNodesLeft(tree, node, TEX_ON);
        return;
    }
    if (_ISONE(node->right)) {
        CutNodesRight(tree, node, TEX_ON);
        return;
    }
    if (_ISZERO(node->left) || _ISZERO(node->right)) {
        ReplaceToZero(tree, node);
        // printf("%p\n", node);
        return;
    }
}

void SimplyDIV(Forest *tree, Node *node)
{
    GONDON(tree)
    if (_ISZERO(node->left)) {
        ReplaceToZero(tree, node);
        return;
    }
}

void SimplyPOW(Forest *tree, Node *node)
{
    GONDON(tree)
    if (_ISONE(node->right)) {
        CutNodesRight(tree, node, TEX_ON);
        return;
    }
}

void CutNodesLeft(Forest *tree, Node *node, int mode)
{
    GONDON(tree)
    if (mode == TEX_ON) {
        DropExprTex(tree, tree->root, NULL);
        DropBeginEqTex(tree, node);
    }
    if (node->parent) {
        (node->parent->left == node) ? node->parent->left = node->right : node->parent->right = node->right;
        node->right->parent = node->parent;
    }
    else {
        tree->root = node->right;
        node->parent = NULL;
    }
    if (mode == TEX_ON)
        DropEndEqTex(tree, node->right);
    node->right = NULL;
    DeleteNode(tree, node);
}

void CutNodesRight(Forest *tree, Node *node, int mode)
{
    GONDON(tree)
    if (mode == TEX_ON) {
        DropExprTex(tree, tree->root, NULL);
        DropBeginEqTex(tree, node);
    }
    if (node->parent) {
        (node->parent->left == node) ? node->parent->left = node->left : node->parent->right = node->left;
        node->left->parent = node->parent;
    }
    else {
        tree->root = node->left;
        node->parent = NULL;
    }
    if (mode == TEX_ON)
        DropEndEqTex(tree, node->left);
    node->left = NULL;
    DeleteNode(tree, node);
}

void ReplaceToZero(Forest *tree, Node *node)
{
    GONDON(tree)
    DropExprTex(tree, tree->root, NULL);
    DropBeginEqTex(tree, node);
    if (node->parent) {
        if (node->parent->left == node)  {
            node->parent->left = _NUM(0);
            node->parent->left->parent = node->parent;
            DropEndEqTex(tree, node->parent->left);
        }
        else {
            node->parent->right = _NUM(0);
            node->parent->right->parent = node->parent;
            DropEndEqTex(tree, node->parent->right);
        }
    }
    else {
        tree->root = _NUM(0);
        DropEndEqTex(tree, tree->root);
    }
    DeleteNode(tree, node);
}

void ConstantFolding(Forest *tree, Node *node, bool *finded)
{
    GONDON(tree)
    if (node == NULL || *finded)
        return;
    if (node->type == VAR) {
        *finded = true;
        return;
    }
    ConstantFolding(tree, node->left, finded);
    if (*finded) {
        *finded = false;
        ConstantFolding(tree, node->right, finded);
        *finded = true;
        return;
    }
    ConstantFolding(tree, node->right, finded);
    if (*finded)
        return;
    FoldExpr(tree, node);
}

void FoldExpr(Forest *tree, Node *node)
{
    GONDON(tree)
    if (node->type == NUM)
        return;
    DropExprTex(tree, tree->root, NULL);
    DropBeginEqTex(tree, node);
    node->value.number = CalcNode(tree, node);
    node->type = NUM;
    DeleteNode(tree, node->left);
    DeleteNode(tree, node->right);
    node->left = NULL;
    node->right = NULL;
    DropEndEqTex(tree, node);
}

double CalcNode(Forest *tree, const Node *node)
{
    double res = 0;
    switch (node->type) {
        case NUM: return node->value.number;
        case OP:  switch(node->value.op) {
            case OP_ADD: res = node->left->value.number + node->right->value.number;     break;
            case OP_SUB: res = node->left->value.number - node->right->value.number;     break;
            case OP_MUL: res = node->left->value.number * node->right->value.number;     break;
            case OP_DIV: res = node->left->value.number / node->right->value.number;     break;
            case OP_POW: res = pow(node->left->value.number, node->right->value.number); break;
            case OP_SIN: res = sin(node->right->value.number);                           break;
            case OP_COS: res = cos(node->right->value.number);                           break;
            case OP_TG:  res = tan(node->right->value.number);                           break;
            case OP_CTG: res = 1.0 / tan(node->right->value.number);                     break;
            default: GONDON(false);
            }
            break;
        default: GONDON(false);
    }
    if (GetCmpSign(res, 0) == 0)
        res = 0;
    return res;
}

int GetCmpSign(double a, double b)
{
    if (a - b > DELT)
        return MORE;
    else if (a - b < -DELT)
        return LESS;
    return EQUAL;
}