#include "../h_files/special_types.h"
#include "../h_files/dsl.h"
#include "../h_files/tree.h"

arithmetic_op get_complex_op(const char user_input[])
{
    arithmetic_op op = UKS;

    if (strcmp(user_input, "log") == 0)
        op = LOG;
    if (strcmp(user_input, "cos") == 0)
        op = COS;
    if (strcmp(user_input, "sin") == 0)
        op = SIN;
    if (strcmp(user_input, "tan") == 0)
        op = TAN;
    if (strcmp(user_input, "cot") == 0)
        op = COT;
    if (strcmp(user_input, "arccos") == 0)
        op = ARCCOS;
    if (strcmp(user_input, "arcsin") == 0)
        op = ARCSIN;
    if (strcmp(user_input, "arctan") == 0)
        op = ARCTAN;
    if (strcmp(user_input, "arccot") == 0)
        op = ARCCOT;
    if (strcmp(user_input, "ch") == 0)
        op = CH;
    if (strcmp(user_input, "sh") == 0)
        op = SH;
    if (strcmp(user_input, "th") == 0)
        op = TH;
    if (strcmp(user_input, "cth") == 0)
        op = CTH;
    if (strcmp(user_input, "ln") == 0)
        op = LN;
    if (strcmp(user_input, "if") == 0)
        op = IF;
    if (strcmp(user_input, "while") == 0)
        op = WHILE;
    if (strcmp(user_input, "for") == 0)
        op = FOR;
    return op;
}

node_t * node_ctor(double value, type_t type, node_t *left_child, node_t *right_child)
{
    node_t *tmp = (node_t *) calloc(1, sizeof(node_t));
    if (tmp == NULL)
    {
        PRINT_COLOR(EXTRA_RED_, "MEMORY ALLOCATION ERROR WHILE DOING node_ctor\n");
        return NULL;
    }

    switch (type)
    {
        case OP : tmp->value.op     = (arithmetic_op)value; break;
        case NUM: tmp->value.number = value; break;
        case VAR: tmp->value.var    = (variable)value; break;
        case SST: tmp->value.sub    = (int)value; break;
        default : PRINT_COLOR(EXTRA_RED_, "UNKNOWN VALUE TYPE WHILE DOING node_ctor\n"); return NULL;
    }

    tmp->type = type;
    tmp->left_child = left_child;
    tmp->right_child = right_child;
    tmp->parent = NULL;

    return tmp;
}

int tree_dtor(node_t *root)
{
    assert(root);

    if (root == NULL)
        return 0;

    if (root->left_child)
        node_dtor(&root->left_child);

    if (root->right_child)
        node_dtor(&root->right_child);

    root->left_child = NULL;
    root->right_child = NULL;
    root->parent = NULL;
    free(root);

    return 1; // TODO error_codes
}

int node_dtor(node_t **node)
{
    assert(node);

    if ((*node) == NULL)
        return 1;

    node_dtor(&(*node)->left_child);
    node_dtor(&(*node)->right_child);

    (*node)->parent = NULL;

    node_t *tmp = *node;
    *node = NULL;
    free(tmp);

    return 1;
}

bool is_unary(node_t *node)
{
    if (is_op(node))
        return node->value.op == COS || node->value.op == SIN || node->value.op == TAN || node->value.op == COT ||
            node->value.op == ARCCOS || node->value.op == ARCSIN || node->value.op == ARCTAN || node->value.op == ARCCOT
            || node->value.op == SH || node->value.op == CH || node->value.op == TH || node->value.op == CTH;

    return false;
}

node_t *copy_node(const node_t *node, node_t *parent)
{
    if (node == NULL)
        return NULL;

    node_t *tmp = (node_t *) calloc(1, sizeof(node_t));
    if (tmp == NULL)
    {
        PRINT_COLOR(EXTRA_RED_, "MEMORY ALLOCATION ERROR WHILE DOING copy_ctor\n");
        return NULL;
    }

    tmp->parent = parent;
    tmp->value = node->value;
    tmp->type = node->type;

    tmp->left_child = copy_node(node->left_child, tmp);
    tmp->right_child = copy_node(node->right_child, tmp);

    return tmp;
}

void set_parent(node_t *root)
{
    if (root->left_child != NULL)
    {
        root->left_child->parent = root;
        set_parent(root->left_child);
    }

    if (root->right_child != NULL)
    {
        root->right_child->parent = root;
        set_parent(root->right_child);
    }
}

bool is_num(node_t *node)
{
    return node->type == NUM;
}

bool is_op(node_t *node)
{
    return node->type == OP;
}

bool node_is_number(node_t *node, double num)
{
    return node->type == NUM && is_zero(node->value.number - num);
}

//--------------------------------------------------------------------------------------------------
//                                 RECURSIVE DESCENT
//----------------------------------------------------------------------------------------------------

node_t * get_tree(const char *str)
{
    int idx = 0;
    node_t * node = get_assignment(str, &idx);
    if (str[idx] != '$')
        syntax_error(str, -1);

    idx++;
    return node;
}

node_t * get_log(const char *str, int *idx)
{
    node_t *left_child = get_fractions(str, idx);

    if (str[*idx] != '(')
        syntax_error(str, *idx);

    node_t *right_child = get_fractions(str, idx);

    return _LOG(left_child, right_child);
}

node_t * get_special_operation(const char *str, int *idx)
{
    arithmetic_op complex_op = get_complex_op(str + *idx);

    switch (complex_op)
    {
        case LOG   : *idx += 3; return get_log(str, idx);
        case COS   : *idx += 3; return _COS(get_fractions(str, idx));
        case SIN   : *idx += 3; return _SIN(get_fractions(str, idx));
        case TAN   : *idx += 3; return _TAN(get_fractions(str, idx));
        case COT   : *idx += 3; return _COT(get_fractions(str, idx));
        case ARCSIN: *idx += 6; return _ARCSIN(get_fractions(str, idx));
        case ARCCOS: *idx += 6; return _ARCCOS(get_fractions(str, idx));
        case ARCTAN: *idx += 6; return _ARCTAN(get_fractions(str, idx));
        case ARCCOT: *idx += 6; return _ARCCOT(get_fractions(str, idx));
        case CH    : *idx += 2; return _CH(get_fractions(str, idx));
        case SH    : *idx += 2; return _SH(get_fractions(str, idx));
        case TH    : *idx += 2; return _TH(get_fractions(str, idx));
        case CTH   : *idx += 3; return _CTH(get_fractions(str, idx));
        case LN    : *idx += 2; return _LN(get_fractions(str, idx));
        default    : return NULL;
    }
}

node_t * get_variable_rd(const char *str, int *idx)
{
    if (str[*idx] == 'x')
    {
        (*idx)++;
        return _VAR(VAR_X);
    }
    if (str[*idx] == 'y')
    {
        (*idx)++;
        return _VAR(VAR_Y);
    }
    if (str[*idx] == 'z')
    {
        (*idx)++;
        return _VAR(VAR_Z);
    }

    return NULL;
}

node_t * get_num(const char *str, int *idx)
{
    double val = 0;
    int begin_idx = *idx;

    while ('0' <= str[*idx] && str[*idx] <= '9')
    {
        val = val * 10 + str[*idx] - '0';
        (*idx)++;
    }

    if (begin_idx == *idx)
        syntax_error(str, *idx);

    if (str[*idx] == '.')
    {
        (*idx)++;
        int exp = 0;
        double tail = 0;
        while ('0' <= str[*idx] && str[*idx] <= '9')
        {
            tail = tail * 10 + str[*idx] - '0';
            (*idx)++;
            exp++;
        }
        if (exp == 0)
            syntax_error(str, *idx);

        val = val + tail * pow(10, -exp);
    }

    return _NUM(val);
}

node_t * get_unary(const char *str, int *idx)
{
    node_t *node = get_special_operation(str, idx);
    if (node != NULL)
        return node;

    node = get_variable_rd(str, idx);
    if (node != NULL)
        return node;

    return get_num(str, idx);
}

node_t * get_add_sub(const char *str, int *idx)
{
    node_t * left_node = get_mul_div(str, idx);

    while (str[*idx] == '+' || str[*idx] == '-')
    {
        int op = str[*idx];
        (*idx)++;
        node_t * right_node = get_mul_div(str, idx);
        if (op == '+')
            left_node = _ADD(left_node, right_node);
        else
            left_node = _SUB(left_node, right_node);
    }

    return left_node;
}

node_t * get_exp(const char *str, int *idx)
{
    node_t *left_node = get_fractions(str, idx);

    while (str[*idx] == '^')
    {
        (*idx)++;
        node_t * right_node = get_fractions(str, idx);

        left_node = _EXP(left_node, right_node);
    }

    return left_node;
}

node_t * get_mul_div(const char *str, int *idx)
{
    node_t * left_node = get_exp(str, idx);

    while (str[*idx] == '*' || str[*idx] == '/')
    {
        int op = str[*idx];
        (*idx)++;
        node_t * right_node = get_exp(str, idx);
        if (op == '*')
            left_node = _MUL(left_node, right_node);
        else
            left_node = _DIV(left_node, right_node);
    }

    return left_node;
}

node_t * get_assignment(const char *str, int *idx)
{
    node_t *node = _OP;
    int begin_idx = *idx;
    node_t *var = get_variable_rd(str, idx);
    if (str[*idx] == '=')
    {
        (*idx)++;
        node_t *right_node = get_add_sub(str, idx);
        node->left_child = var;
        node->right_child = right_node;
    }
    if (*idx == begin_idx)
        syntax_error(str, *idx);

    return node;
}

node_t * get_fractions(const char *str, int *idx)
{
    node_t * node = NULL;

    if (str[*idx] == '(')
    {
        (*idx)++;
        node = get_add_sub(str, idx);
        if (str[*idx] != ')')
            syntax_error(str, *idx);

        (*idx)++;
        return node;
    }
    else
        return get_unary(str, idx);
}

[[noreturn]] void syntax_error(const char *str, int idx)
{
    int i = -1;

    if (idx == -1)
    {
        PRINT_COLOR(RED_, "ABSENCE OF THE '$' sign in equation\n");
    }
    else
    {
        do
        {
            i++;

            if (i == idx-1)
            {
                PRINT_COLOR(EXTRA_RED_, "%c", str[i]);
            }
            else
            {
                printf("%c", str[i]);
            }
        } while (str[i] != '$');
    }
    putchar('\n');
    exit(0);
}