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
    if (strcmp(user_input, "idesh_k_doske?") == 0)
        op = IF;
    if (strcmp(user_input, "poka_stepyxa") == 0)
        op = WHILE;
    if (strcmp(user_input, "bespredelny_monstr") == 0)
        op = FOR;
    if (strcmp(user_input, "haliavy_ne_budet") == 0)
        op = CALL;
    if (strcmp(user_input, "sha_koknet") == 0)
        op = DEF;
    if (strcmp(user_input, "podpisivay_PSG") == 0)
        op = RET;
    if (strcmp(user_input, "op") == 0)
        op = OPRTN;
    if (strcmp(user_input, "param") == 0)
        op = PARAM;
    if (strcmp(user_input, "otchislit") == 0)
        op = INIT;
    if (strcmp(user_input, "MIPT") == 0)
        op = END;
    if (strcmp(user_input, "v_kopeiky") == 0)
        op = FIGOBR;
    if (strcmp(user_input, "iz_kopeiki") == 0)
        op = FIGCBR;
    if (strcmp(user_input, "sqrt") == 0)
        op = SQRT;
    return op;
}

bool is_op(const token_t *tokens, int idx, arithmetic_op op)
{
    const node_t *node = tokens[idx].node;
    return node != NULL && node->type == OP && node->value.op == op;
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
        case VAR: tmp->value.var    = (int)value; break;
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

    return 1;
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
            || node->value.op == SH || node->value.op == CH || node->value.op == TH || node->value.op == CTH || node->value.op == SQRT;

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
    if (node == NULL)
        return false;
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
