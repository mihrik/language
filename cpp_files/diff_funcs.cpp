#include "../h_files/diff.h"
#include "../h_files/dsl.h"
#include "../h_files/tree.h"

#define RETURN_EVAL_NODE_(sign) {\
    return eval_equation(root->left_child, x_meaning) sign eval_equation(root->right_child, x_meaning);\
}

double calculations (node_t *root, double x_meaning)
{
    switch (root->value.op)
    {
        case ADD   : RETURN_EVAL_NODE_(+);
        case SUB   : RETURN_EVAL_NODE_(-);
        case MUL   : RETURN_EVAL_NODE_(*);
        case DIV   : RETURN_EVAL_NODE_(/);
        case EXP   : return pow(eval_equation(root->left_child, x_meaning), eval_equation(root->right_child, x_meaning));
        case LOG   : return log(eval_equation(root->right_child, x_meaning)) / log(eval_equation(root->left_child, x_meaning));
        case COS   : return cos(eval_equation(root->left_child, x_meaning));
        case SIN   : return sin(eval_equation(root->left_child, x_meaning));
        case TAN   : return tan(eval_equation(root->left_child, x_meaning));
        case COT   : return 1 / tan(eval_equation(root->left_child, x_meaning));
        case ARCCOS: return acos(eval_equation(root->left_child, x_meaning));
        case ARCSIN: return asin(eval_equation(root->left_child, x_meaning));
        case ARCTAN: return atan(eval_equation(root->left_child, x_meaning));
        case ARCCOT: return M_PI / 2 - atan(eval_equation(root->left_child, x_meaning));
        case CH    : return cosh(eval_equation(root->left_child, x_meaning));
        case SH    : return sinh(eval_equation(root->left_child, x_meaning));
        case TH    : return tanh(eval_equation(root->left_child, x_meaning));
        case CTH   : return 1 / tanh(eval_equation(root->left_child, x_meaning));
        case LN    : return log(eval_equation(root->left_child, x_meaning));
        case SQRT  : return pow(eval_equation(root->left_child, x_meaning), 0.5);
        case ASSGN :
        case OBR   :
        case CBR   :
        case END   :
        case FIGCBR:
        case FIGOBR:
        case PRINT :
        case IF    :
        case WHILE :
        case FOR   :
        case OPRTN :
        case DEF   :
        case PARAM :
        case CALL  :
        case RET   :
        case INIT  :
        case UKS   : return NAN;
    }

    return 0;
}

double eval_equation(node_t *root, double x_meaning)
{
    switch (root->type)
    {
        case NUM: return root->value.number;
        case VAR: return x_meaning;
        case OP :
                 {
                      return calculations(root, x_meaning);
                 }
        case SST : return NAN;
    }

    return 0;
}

#undef RETURN_EVAL_NODE_

node_t * diff_add(const node_t *node, int var)
{
    return _ADD(_DL, _DR);
}

node_t * diff_sub(const node_t *node, int var)
{
    return _SUB(_DL, _DR);
}

node_t * diff_mul(const node_t *node, int var)
{
    return _ADD(_MUL(_DL, _CR), _MUL(_CL, _DR));
}

node_t * diff_div(const node_t *node, int var)
{
    return _DIV(_SUB(_MUL(_DL, _CR), _MUL(_CL, _DR)), _MUL(_CR, _CR));
}

node_t * diff_log(const node_t *node, int var)
{
    return _DIV(_SUB(_DIV(_MUL(_DR, _LN(_CL)), _CR), _DIV(_MUL(_DL, _LN(_CR)), _CL)), _MUL(_LN(_CL), _LN(_CL)));
}

node_t * diff_exp(const node_t *node, int var)
{
    if (is_num(node->right_child))
        return _MUL(_DL, _MUL(_CR, _EXP(_CL, _SUB(_CR, _NUM(1)))));

    return _MUL(_EXP(_CL, _CR), _ADD(_DIV(_MUL(_CR, _DL), _CL), _MUL(_LN(_CL), _DR)));
}

node_t * diff_sin(const node_t *node, int var)
{
    return _MUL(_DL, _COS(_CL));
}

node_t * diff_cos(const node_t *node, int var)
{
    return _SUB(_NUM(0), _MUL(_DL, _SIN(_CL)));
}

node_t * diff_tan(const node_t *node, int var)
{
    return _MUL(_DL, _DIV(_NUM(1), _EXP(_COS(_CL), _NUM(2))));
}

node_t * diff_cot(const node_t *node, int var)
{
    return _SUB(_NUM(0), _MUL(_DL, _DIV(_NUM(1), _EXP(_SIN(_CL), _NUM(2)))));
}

node_t * diff_arcsin(const node_t *node, int var)
{
    return _MUL(_DL, _DIV(_NUM(1), _EXP(_SUB(_NUM(1), _EXP(_CL, _NUM(2))), _NUM(0.5))));
}

node_t * diff_arccos(const node_t *node, int var)
{
    return _MUL(_NUM(-1), _MUL(_DL, _DIV(_NUM(1), _EXP(_SUB(_NUM(1), _EXP(_CL, _NUM(2))), _NUM(0.5)))));
}

node_t * diff_arctan(const node_t *node, int var)
{
    return _MUL(_DL, _DIV(_NUM(1), _ADD(_NUM(1), _EXP(_CL, _NUM(2)))));
}

node_t * diff_arccot(const node_t *node, int var)
{
    return _MUL(_NUM(-1), _MUL(_DL, _DIV(_NUM(1), _ADD(_NUM(1), _EXP(_CL, _NUM(2))))));
}

node_t * diff_sh(const node_t *node, int var)
{
    return _MUL(_DL, _CH(_CL));
}

node_t * diff_ch(const node_t *node, int var)
{
    return _MUL(_DL, _SH(_CL));
}

node_t * diff_th(const node_t *node, int var)
{
    return _MUL(_DL, _DIV(_NUM(1), _EXP(_CH(_CL), _NUM(2))));
}

node_t * diff_cth(const node_t *node, int var)
{
    return _SUB(_NUM(0), _MUL(_DL, _DIV(_NUM(1), _EXP(_SH(_CL), _NUM(2)))));
}

node_t * differentiate_op(const node_t *node, int var)
{
    switch (node->value.op)
    {
        case ADD   : return diff_add(node, var);
        case SUB   : return diff_sub(node, var);
        case MUL   : return diff_mul(node, var);
        case DIV   : return diff_div(node, var);
        case LOG   : return diff_log(node, var);
        case EXP   : return diff_exp(node, var);
        case SIN   : return diff_sin(node, var);
        case COS   : return diff_cos(node, var);
        case TAN   : return diff_tan(node, var);
        case COT   : return diff_cot(node, var);
        case ARCSIN: return diff_arcsin(node, var);
        case ARCCOS: return diff_arccos(node, var);
        case ARCTAN: return diff_arctan(node, var);
        case ARCCOT: return diff_arccot(node, var);
        case SH    : return diff_sh(node, var);
        case CH    : return diff_ch(node, var);
        case TH    : return diff_th(node, var);
        case CTH   : return diff_cth(node, var);
        case LN    :
        case SQRT  :
        case OBR   :
        case CBR   :
        case PRINT :
        case FIGCBR:
        case FIGOBR:
        case IF    :
        case DEF   :
        case CALL  :
        case WHILE :
        case FOR   :
        case RET   :
        case END   :
        case PARAM :
        case ASSGN :
        case OPRTN :
        case INIT  :
        case UKS   : return NULL;
    }

    return NULL;
}

node_t * diff(const node_t *node, int var)
{
    switch (node->type)
    {
        case NUM: return _NUM(0);
        case VAR: return _NUM(node->value.var == var);
        case OP : return differentiate_op(node, var);
        default :  PRINT_COLOR(EXTRA_RED_, "Неизвестный член выражения\n"); return NULL;
    }

    return NULL;
}

node_t * find_derivative(node_t *node, bool *error, int var)
{
    node_t *derivative = diff(node, var);
    simplifier(&derivative, error);

    return derivative;
}

#define SUBSTITUTE_TO_ONE_ {\
    tree_dtor(*node);\
    *node = _NUM(1);\
    (*changes)++;\
    return;\
}

#define SUBSTITUTE_TO_ZERO_ {\
    tree_dtor(*node);\
    *node = _NUM(0);\
    (*changes)++;\
    return;\
}

#define SUBSTITUTE_TO_LEFT_ {\
    node_t *tmp2 = copy_node((*node)->left_child, (*node)->parent);\
    tree_dtor(*node);\
    *node = tmp2;\
    (*changes)++;\
    return;\
}

#define SUBSTITUTE_TO_RIGHT_ {\
    node_t *tmp2 = copy_node((*node)->right_child, (*node)->parent);\
    tree_dtor(*node);\
    *node = tmp2;\
    (*changes)++;\
    return;\
}

bool equal_vars(node_t *node1, node_t *node2)
{
    return node1->type == VAR && node2->type == VAR && node2->value.var == node1->value.var;
}

void simplify_add(node_t **node, int *changes)
{
    if (node_is_number((*node)->left_child, 0))
    {
        SUBSTITUTE_TO_RIGHT_;
    }
    if (node_is_number((*node)->right_child, 0))
    {
        SUBSTITUTE_TO_LEFT_;
    }
}

void simplify_sub(node_t **node, int *changes)
{
    if (node_is_number((*node)->left_child, 0) && is_num((*node)->right_child))
    {
        (*node)->right_child->value.number = -(*node)->right_child->value.number;
        SUBSTITUTE_TO_RIGHT_;
    }
    else if (node_is_number((*node)->left_child, 0))
    {
        (*node)->value.op = MUL;
        (*node)->left_child->value.number = -1;
        (*changes)++;
        return;
    }
    if (node_is_number((*node)->right_child, 0))
    {
        SUBSTITUTE_TO_LEFT_;
    }
}

void simplify_mul(node_t **node, int *changes)
{
    if (node_is_number((*node)->left_child, 0))
    {
        SUBSTITUTE_TO_ZERO_;
    }
    if (node_is_number((*node)->right_child, 0))
    {
        SUBSTITUTE_TO_ZERO_;
    }
    if (node_is_number((*node)->right_child, 1))
    {
        SUBSTITUTE_TO_LEFT_;
    }
    if (node_is_number((*node)->left_child, 1))
    {
        SUBSTITUTE_TO_RIGHT_;
    }
}

void simplify_div(node_t **node, int* changes)
{
    if (node_is_number((*node)->left_child, 0))
    {
            SUBSTITUTE_TO_ZERO_;
    }
    if (equal_vars((*node)->left_child, (*node)->right_child))
    {
        SUBSTITUTE_TO_ONE_;
    }
    if (node_is_number((*node)->right_child, 1))
    {
        SUBSTITUTE_TO_LEFT_;
    }
}

void check_div(node_t **node, bool *error)
{
    if (node_is_number((*node)->right_child, 0))
    {
        PRINT_COLOR(EXTRA_RED_, "Деление на ноль\n");
        *error = true;
        return;
    }
}

void simplify_exp(node_t **node, int *changes)
{
    if (node_is_number((*node)->right_child, 0))
    {
        SUBSTITUTE_TO_ONE_;
    }
    if (node_is_number((*node)->right_child, 1))
    {
        SUBSTITUTE_TO_LEFT_;
    }
    if (node_is_number((*node)->left_child, 1))
    {
        SUBSTITUTE_TO_ONE_;
    }
    if (node_is_number((*node)->left_child, 0) && is_num((*node)->right_child))
    {
        SUBSTITUTE_TO_ZERO_;
    }
}

void check_exp(node_t **node, bool *error)
{
    if (node_is_number((*node)->left_child, 0) && is_num((*node)->right_child))
    {
        if ((*node)->right_child->value.number < -EPSILON)
        {
            PRINT_COLOR(EXTRA_RED_, "Ошибка деления на ноль вида [0^(-x), x > 0]\n");
            *error = true;
            return;
        }
    }
    if (node_is_number((*node)->right_child, 0))
    {
        if (node_is_number((*node)->left_child, 0))
        {
            PRINT_COLOR(EXTRA_RED_, "Неопределённость вида [0^0]\n");
            *error = true;
            return;
        }
    }
}

void simplify_log(node_t **node, int *changes)
{
    if (node_is_number((*node)->right_child, 1) && is_num((*node)->left_child))
    {
        SUBSTITUTE_TO_ZERO_;
    }
    if (is_num((*node)->left_child) && is_num((*node)->right_child) && is_zero((*node)->right_child->value.number - (*node)->left_child->value.number))
        SUBSTITUTE_TO_ONE_;
}

void check_log(node_t **node, bool *error)
{
    if ((*node)->left_child->type == NUM && (is_zero((*node)->left_child->value.number - 1) || (*node)->left_child->value.number < -EPSILON || is_zero((*node)->left_child->value.number)))
    {
            PRINT_COLOR(EXTRA_RED_, "Основание логарифма должно быть положительным и отличаться от единицы\n");
            *error = true;
            return;
    }
    if ((*node)->right_child->type == NUM && ((*node)->right_child->value.number < -EPSILON || is_zero((*node)->right_child->value.number)))
    {
            PRINT_COLOR(EXTRA_RED_, "Подлогарифмическое выражение должно быть положительным\n");
            *error = true;
            return;
    }
}

#undef SUBSTITUTE_TO_ONE_
#undef SUBSTITUTE_TO_ZERO_
#undef SUBSTITUTE_TO_LEFT_
#undef SUBSTITUTE_TO_RIGHT_

void simplify_operation(node_t **node, int *changes, bool *error)
{
    switch((*node)->value.op)
    {
        case ADD   :
        {
            simplify_add(node, changes); break;
        }
        case MUL   :
        {
            simplify_mul(node, changes); break;
        }
        case DIV   :
        {
            check_div(node, error);
            if (*error)
                return;

            simplify_div(node, changes); break;
        }
        case EXP   :
        {
            check_exp(node, error);
            if (*error)
                return;

            simplify_exp(node, changes); break;
        }
        case SUB   :
        {
            simplify_sub(node, changes); break;
        }
        case LOG   :
        {
            check_log(node, error);
            if (*error)
                return;

            simplify_log(node, changes); break;
        }
        case COS   :
        case LN    :
        case SIN   :
        case TAN   :
        case ARCCOS:
        case ARCSIN:
        case SQRT  :
        case RET   :
        case ARCTAN:
        case ARCCOT:
        case SH    :
        case CH    :
        case TH    :
        case CTH   :
        case COT   :
        case PRINT :
        case ASSGN :
        case WHILE :
        case FOR   :
        case PARAM :
        case IF    :
        case CBR   :
        case OBR   :
        case DEF   :
        case CALL  :
        case FIGOBR:
        case INIT  :
        case FIGCBR:
        case END   :
        case OPRTN : break;
        case UKS   : *error = true;
    }
}

void delete_neutrals(node_t **node, int *changes, bool *error)
{
    if (*error == true)
        return;

    if (*node == NULL)
        return;

    if ((*node)->right_child == NULL && (*node)->left_child == NULL)
        return;

    delete_neutrals(&(*node)->left_child, changes, error);
    delete_neutrals(&(*node)->right_child, changes, error);

    if ((*node)->type == OP)
    {
        simplify_operation(node, changes, error);
    }
}

#define SUBSTITUTE_TO_(expr) {\
    node_t *tmp = _NUM(expr);\
    tree_dtor(*node);\
    *node = tmp;\
    (*changes)++;\
    return;\
}

bool is_zero(double num)
{
    return fabs(num) < EPSILON;
}

void delete_similar(node_t **node, int *changes, bool *error)
{
    if (*error)
        return;

    if (node == NULL || *node == NULL)
        return;

    if ((*node)->right_child == NULL && (*node)->left_child == NULL)
        return;

    delete_similar(&(*node)->left_child, changes, error);
    delete_similar(&(*node)->right_child, changes, error);

    bool may_be_simplified = (is_op((*node)) && is_num((*node)->left_child) && is_num((*node)->right_child));

    if (may_be_simplified)
    {
        similar_ops(node, changes, error);
    }
}

void similar_ops(node_t **node, int *changes, bool *error)
{
    double num1 = (*node)->left_child->value.number;
    double num2 = (*node)->right_child->value.number;

    switch ((*node)->value.op)
    {
        case ADD   :
        {
            SUBSTITUTE_TO_(num1 + num2);
        }
        case SUB   :
        {
            SUBSTITUTE_TO_(num1 - num2);
        }
        case MUL   :
        {
            SUBSTITUTE_TO_(num1 * num2);
        }
        case DIV   :
        {
            check_div(node, error);
            if (*error)
                return;

            SUBSTITUTE_TO_(num1 / num2);
        }
        case EXP   :
        {
            check_exp(node, error);
            if (*error)
                return;

            SUBSTITUTE_TO_(pow(num1, num2));
        }
        case COS   :
        case SIN   :
        case TAN   :
        case COT   :
        case ARCCOS:
        case SQRT  :
        case ARCSIN:
        case ARCTAN:
        case ARCCOT:
        case TH    :
        case SH    :
        case PRINT :
        case CH    :
        case CTH   :
        case LN    :
        case LOG   :
        case OPRTN :
        case ASSGN :
        case IF    :
        case FOR   :
        case RET   :
        case WHILE :
        case OBR   :
        case CBR   :
        case FIGCBR:
        case PARAM :
        case FIGOBR:
        case END   :
        case INIT  :
        case DEF   :
        case CALL  : return;
        case UKS   : *error = true;
    }
}

#undef SUBSTITUTE_TO_

void simplifier(node_t **root, bool *error)
{
    int changes = 0;

    do
    {
        changes = 0;
        delete_neutrals(root, &changes, error);
        delete_similar(root, &changes, error);
        set_parent(*root);
    } while (changes != 0);
}

int get_node_leafs(const node_t *node)
{
    if (node == NULL)
        return 0;

    if (node->left_child == NULL && node->right_child == NULL)
        return 1;
    else
        return get_node_leafs(node->left_child) + get_node_leafs(node->right_child);
}