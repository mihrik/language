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
    if (strcmp(user_input, "call") == 0)
        op = CALL;
    if (strcmp(user_input, "def") == 0)
        op = DEF;
    if (strcmp(user_input, "return") == 0)
        op = RET;
    if (strcmp(user_input, "op") == 0)
        op = OPRTN;
    if (strcmp(user_input, "param") == 0)
        op = PARAM;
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

//--------------------------------------------------------------------------------------------------
//                                 RECURSIVE DESCENT
//----------------------------------------------------------------------------------------------------

node_t * get_tree(recursive_descend_t *rd)
{
    node_t * node = get_def(rd);

    if (rd->has_error || rd->tokens[rd->idx].node != NULL)
    {
        tree_dtor(node);
        return syntax_error(rd);
    }

    return node;
}

node_t * get_statement(recursive_descend_t *rd)
{
    node_t * node = get_if(rd);
    if (node != NULL)
        return node;

    node = get_while(rd);
    if (node != NULL)
        return node;

    node = get_for(rd);
    if (node != NULL)
        return node;

    node = get_assignment(rd);

    return node;
}

node_t * get_call(recursive_descend_t *rd)
{
    node_t *name = NULL;
    node_t *params = NULL;

    if (is_op(rd->tokens, rd->idx, CALL))
    {
        rd->idx++;

        if (!is_op(rd->tokens, rd->idx, OBR))
        {
            return syntax_error(rd);
        }
        rd->idx++;

        name = get_variable_rd(rd);
        if (name == NULL)
        {
            return syntax_error(rd);
        }

        if (!is_op(rd->tokens, rd->idx, CBR))
        {
            tree_dtor(name);
            return syntax_error(rd);
        }
        rd->idx++;

        if (!is_op(rd->tokens, rd->idx, OBR))
        {
            tree_dtor(name);
            return syntax_error(rd);
        }
        rd->idx++;

        params = get_params(rd);
        if (rd->has_error)
        {
            tree_dtor(name);
            return NULL;
        }

        if (!is_op(rd->tokens, rd->idx, CBR))
        {
            tree_dtor(name);
            tree_dtor(params);
            return syntax_error(rd);
        }
        rd->idx++;

        node_t *call = _CALL(name, params);

        return call;
    }

    return NULL;
}

node_t *get_params(recursive_descend_t *rd)
{
    node_t *params = NULL;
    node_t *param_node = NULL;

    if (!is_op(rd->tokens, rd->idx, CBR))
    {
        bool has_end = false;

        do
        {
            node_t *par = get_add_sub(rd);
            if (par == NULL)
            {
                tree_dtor(params);
                return syntax_error(rd);
            }

            node_t *next = _PARAM(par, NULL);
            if (next == NULL)
            {
                tree_dtor(par);
                tree_dtor(params);
                syntax_error(rd);
            }

            if (params == NULL)
                params = next;
            else
                param_node->right_child = next;

            param_node = next;

            has_end = is_op(rd->tokens, rd->idx, END);
            if (has_end)
                rd->idx++;
        } while (has_end);
    }

    return params;
}

node_t * get_def(recursive_descend_t *rd)
{
    node_t *op_node = NULL;
    node_t *name = NULL;
    node_t *definition = NULL;

    if (is_op(rd->tokens, rd->idx, DEF))
    {
        rd->idx++;

        if (!is_op(rd->tokens, rd->idx, OBR))
        {
            return syntax_error(rd);
        }
        rd->idx++;

        name = get_variable_rd(rd);
        if (name == NULL)
        {
            return syntax_error(rd);
        }

        if (!is_op(rd->tokens, rd->idx, CBR))
        {
            tree_dtor(name);
            return syntax_error(rd);
        }
        rd->idx++;
        if (!is_op(rd->tokens, rd->idx, FIGOBR))
        {
            tree_dtor(name);
            return syntax_error(rd);
        }
        rd->idx++;

        definition = get_statement(rd);
        if (definition == NULL)
        {
            tree_dtor(name);
            return syntax_error(rd);
        }
        if (!is_op(rd->tokens, rd->idx, RET))
        {
            tree_dtor(name);
            tree_dtor(definition);
            return syntax_error(rd);
        }
        rd->idx++;
        node_t *ret = _RET(get_add_sub(rd));
        if (!is_op(rd->tokens, rd->idx, END))
        {
            tree_dtor(ret);
            tree_dtor(name);
            tree_dtor(definition);
            return syntax_error(rd);
        }
        rd->idx++;
        if (!is_op(rd->tokens, rd->idx, FIGCBR))
        {
            tree_dtor(ret);
            tree_dtor(name);
            tree_dtor(definition);
            return syntax_error(rd);
        }
        rd->idx++;

        node_t *tail = definition;
        while (tail->right_child != NULL)
            tail = tail->right_child;

        tail->right_child = ret;

        op_node = _OP(NULL, NULL);

        op_node->left_child = _DEF(name, definition);
        op_node->right_child = get_def(rd);
        if (rd->has_error)
        {
            tree_dtor(op_node);
            return NULL;
        }
    }

    return op_node;
}

node_t * get_for(recursive_descend_t *rd)
{
    node_t *op_node = NULL;
    node_t *init = NULL;
    node_t *lim = NULL;
    node_t *incr = NULL;
    node_t *tasks = NULL;

    if (is_op(rd->tokens, rd->idx, FOR))
    {
        rd->idx++;

        if (!is_op(rd->tokens, rd->idx, OBR))
        {
            return syntax_error(rd);
        }
        rd->idx++;

        init = get_assignment(rd);
        if (init == NULL)
        {
            return syntax_error(rd);
        }

        lim = get_add_sub(rd);
        if (lim == NULL)
        {
            tree_dtor(init);
            return syntax_error(rd);
        }
        if (!is_op(rd->tokens, rd->idx, END))
        {
            tree_dtor(lim);
            tree_dtor(init);
            return syntax_error(rd);
        }
        rd->idx++;

        incr = get_assignment(rd);
        if (incr == NULL)
        {
            tree_dtor(init);
            tree_dtor(lim);
            return syntax_error(rd);
        }
        if (!is_op(rd->tokens, rd->idx, CBR))
        {
            tree_dtor(init);
            tree_dtor(lim);
            tree_dtor(incr);
            return syntax_error(rd);
        }
        rd->idx++;

        if (!is_op(rd->tokens, rd->idx, FIGOBR))
        {
            tree_dtor(init);
            tree_dtor(lim);
            tree_dtor(incr);
            return syntax_error(rd);
        }
        rd->idx++;

        tasks = get_statement(rd);

        if (tasks == NULL)
        {
            tree_dtor(init);
            tree_dtor(lim);
            tree_dtor(incr);
            return syntax_error(rd);
        }

        if (!is_op(rd->tokens, rd->idx, FIGCBR))
        {
            tree_dtor(init);
            tree_dtor(lim);
            tree_dtor(incr);
            tree_dtor(tasks);
            return syntax_error(rd);
        }
        rd->idx++;
        node_t *op1 = _OP(tasks, incr);
        op_node = _OP(NULL, NULL);

        op_node->left_child = init;
        init->right_child = _WHILE(lim, op1);
        op_node->right_child = get_statement(rd);
        if (rd->has_error)
        {
            tree_dtor(op_node);
            return NULL;
        }
    }

    return op_node;
}

node_t * get_while(recursive_descend_t *rd)
{
    node_t *op_node = NULL;
    node_t *cond = NULL;
    node_t *tasks = NULL;

    if (is_op(rd->tokens, rd->idx, WHILE))
    {
        rd->idx++;

        if (!is_op(rd->tokens, rd->idx, OBR))
        {
            return syntax_error(rd);
        }
        rd->idx++;

        cond = get_add_sub(rd);
        if (cond == NULL)
        {
            return syntax_error(rd);
        }

        if (!is_op(rd->tokens, rd->idx, CBR))
        {
            tree_dtor(cond);
            return syntax_error(rd);
        }
        rd->idx++;

        if (!is_op(rd->tokens, rd->idx, FIGOBR))
        {
            tree_dtor(cond);
            return syntax_error(rd);
        }
        rd->idx++;

        tasks = get_statement(rd);

        if (tasks == NULL)
        {
            tree_dtor(cond);
            return syntax_error(rd);
        }

        if (!is_op(rd->tokens, rd->idx, FIGCBR))
        {
            tree_dtor(cond);
            tree_dtor(tasks);
            return syntax_error(rd);
        }
        rd->idx++;

        op_node = _OP(NULL, NULL);
        op_node->left_child = _WHILE(cond, tasks);
        op_node->right_child = get_statement(rd);
        if (rd->has_error)
        {
            tree_dtor(op_node);
            return NULL;
        }
    }

    return op_node;
}

node_t * get_if(recursive_descend_t *rd)
{
    node_t *op_node = NULL;
    node_t *cond = NULL;
    node_t *tasks = NULL;

    if (is_op(rd->tokens, rd->idx, IF))
    {
        rd->idx++;

        if (!is_op(rd->tokens, rd->idx, OBR))
        {
            return syntax_error(rd);
        }
        rd->idx++;

        cond = get_add_sub(rd);
        if (cond == NULL)
        {
            return syntax_error(rd);
        }

        if (!is_op(rd->tokens, rd->idx, CBR))
        {
            tree_dtor(cond);
            return syntax_error(rd);
        }
        rd->idx++;

        if (!is_op(rd->tokens, rd->idx, FIGOBR))
        {
            tree_dtor(cond);
            return syntax_error(rd);
        }
        rd->idx++;

        tasks = get_statement(rd);

        if (tasks == NULL)
        {
            tree_dtor(cond);
            return syntax_error(rd);
        }

        if (!is_op(rd->tokens, rd->idx, FIGCBR))
        {
            tree_dtor(cond);
            tree_dtor(tasks);
            return syntax_error(rd);
        }
        rd->idx++;

        op_node = _OP(NULL, NULL);
        op_node->left_child = _IF(cond, tasks);
        op_node->right_child = get_statement(rd);
        if (rd->has_error)
        {
            tree_dtor(op_node);
            return NULL;
        }
    }

    return op_node;
}

node_t * get_assignment(recursive_descend_t *rd)
{
    node_t *op_node = NULL;
    node_t *var = NULL;
    node_t *expr = NULL;

    if ((var = get_variable_rd(rd)) != NULL)
    {
        if (!is_op(rd->tokens, rd->idx, ASSGN))
        {
            tree_dtor(var);
            return syntax_error(rd);
        }
        rd->idx++;

        expr = get_add_sub(rd);
        if (expr == NULL)
        {
            tree_dtor(var);
            return syntax_error(rd);
        }

        if (!is_op(rd->tokens, rd->idx, END))
        {
            tree_dtor(var);
            tree_dtor(expr);
            return syntax_error(rd);
        }
        rd->idx++;
        op_node = _OP(NULL, NULL);
        op_node->left_child = _EQ(var, expr);
        op_node->right_child = get_statement(rd);
        if (rd->has_error)
        {
            tree_dtor(op_node);
            return NULL;
        }
    }

    return op_node;
}

node_t * get_log(recursive_descend_t *rd)
{
    if (!is_op(rd->tokens, rd->idx, OBR))
        return syntax_error(rd);

    node_t *base = get_fractions(rd);
    if (base == NULL)
        return syntax_error(rd);

    if (!is_op(rd->tokens, rd->idx, OBR))
    {
        tree_dtor(base);
        return syntax_error(rd);
    }

    node_t *arg = get_fractions(rd);
    if (arg == NULL)
    {
        tree_dtor(base);
        return syntax_error(rd);
    }

    return _LOG(base, arg);
}

#define EXEC_OP_(op) {\
    rd->idx++;\
    \
    if (!is_op(rd->tokens, rd->idx, OBR))\
        return syntax_error(rd);\
    node_t *arg = get_fractions(rd);\
    if (arg == NULL)\
        return syntax_error(rd);\
    \
    return _ ## op(arg);\
}

node_t * get_special_operation(recursive_descend_t *rd)
{
    node_t *node = rd->tokens[rd->idx].node;
    if (node == NULL || node->type != OP)
        return NULL;

    switch (rd->tokens[rd->idx].node->value.op)
    {
        case LOG   : rd->idx++; return get_log(rd);
        case COS   : EXEC_OP_(COS);
        case SIN   : EXEC_OP_(SIN);
        case TAN   : EXEC_OP_(TAN);
        case COT   : EXEC_OP_(COT);
        case ARCSIN: EXEC_OP_(ARCSIN);
        case ARCCOS: EXEC_OP_(ARCCOS);
        case ARCTAN: EXEC_OP_(ARCTAN);
        case ARCCOT: EXEC_OP_(ARCCOT);
        case CH    : EXEC_OP_(CH);
        case SH    : EXEC_OP_(SH);
        case TH    : EXEC_OP_(TH);
        case CTH   : EXEC_OP_(CTH);
        case LN    : EXEC_OP_(LN);
        case CALL  : return get_call(rd);
        default    : return syntax_error(rd);
    }
}

#undef EXEC_OP_

int find_name(name_table_t name_table, const char *name)
{
    for (size_t i = 0; i < name_table.size; i++)
    {
        if (strcmp(name, name_table.names[i]) == 0)
            return (int)i;
    }

    return -1;
}

node_t * get_variable_rd(recursive_descend_t *rd)
{
    token_t token = rd->tokens[rd->idx];
    if (token.node == NULL || token.node->type != VAR)
        return NULL;
    const char *start = rd->code + token.start_idx;
    size_t len = token.end_idx - token.start_idx;

    char *name = strndup(start, len);
    if (name == NULL)
        return syntax_error(rd);;

    int id = find_or_add_name(rd->names, name);
    free(name);

    if (id < 0)
        return syntax_error(rd);

    rd->idx++;
    return _VAR(id);
}

node_t * get_num(recursive_descend_t *rd)
{
    node_t *node = rd->tokens[rd->idx].node;

    if (node == NULL || node->type != NUM)
        return NULL;

    node_t *res = copy_node(node, NULL);
    if (res != NULL)
        rd->idx++;

    return res;
}

node_t * get_unary(recursive_descend_t *rd)
{
    node_t *node = rd->tokens[rd->idx].node;
    if (node == NULL)
        return NULL;

    switch (node->type)
    {
        case OP : return get_special_operation(rd);
        case VAR: return get_variable_rd(rd);
        case NUM: return get_num(rd);
        default : return syntax_error(rd);
    }
}

node_t * get_add_sub(recursive_descend_t *rd)
{
    node_t * left_node = get_mul_div(rd);
    if (left_node == NULL)
        return syntax_error(rd);

    while (is_op(rd->tokens, rd->idx, ADD) || is_op(rd->tokens, rd->idx, SUB))
    {
        arithmetic_op op = rd->tokens[rd->idx].node->value.op;
        rd->idx++;

        node_t *right_node = get_mul_div(rd);
        if (right_node == NULL)
        {
            tree_dtor(left_node);
            return syntax_error(rd);
        }

        left_node = node_ctor(op, OP, left_node, right_node);
    }

    return left_node;
}

node_t * get_mul_div(recursive_descend_t *rd)
{
    node_t * left_node = get_exp(rd);
    if (left_node == NULL)
        return syntax_error(rd);

    while (is_op(rd->tokens, rd->idx, DIV) || is_op(rd->tokens, rd->idx, MUL))
    {
        arithmetic_op op = rd->tokens[rd->idx].node->value.op;
        rd->idx++;

        node_t * right_node = get_exp(rd);
        if (right_node == NULL)
        {
            tree_dtor(left_node);
            return syntax_error(rd);
        }

        left_node = node_ctor(op, OP, left_node, right_node);
    }

    return left_node;
}

node_t * get_exp(recursive_descend_t *rd)
{
    node_t *left_node = get_fractions(rd);
    if (left_node == NULL)
        return syntax_error(rd);

    if (is_op(rd->tokens, rd->idx, EXP))
    {
        rd->idx++;

        node_t * right_node = get_exp(rd);
        if (right_node == NULL)
        {
            tree_dtor(left_node);
            return syntax_error(rd);
        }

        left_node = _EXP(left_node, right_node);
    }

    return left_node;
}



node_t * get_fractions(recursive_descend_t *rd)
{
    node_t * node = NULL;

    if (is_op(rd->tokens, rd->idx, OBR))
    {
        rd->idx++;
        node = get_add_sub(rd);
        if (node == NULL)
            return syntax_error(rd);

        if (!is_op(rd->tokens, rd->idx, CBR))
        {
            tree_dtor(node);
            return syntax_error(rd);
        }

        rd->idx++;
        return node;
    }
    else
        return get_unary(rd);
}

node_t * syntax_error(recursive_descend_t *rd)
{
    rd->tokens[rd->idx].has_error = true;
    rd->has_error = true;

    return NULL;
}

void create_log(const char code[], token_t *tokens)
{
    FILE *fp = fopen("logfile.log", "w");

    token_t token = tokens[find_bad_token(tokens)];

    size_t start_idx = token.start_idx;
    size_t end_idx   = token.end_idx;
    size_t code_len = strlen(code);

    if (end_idx != 0 || start_idx != 0)
    {
        for (size_t i = 0; i < code_len; i++)
        {
            if (i == start_idx)
            {
                fprintf(fp, "<<<");
            }
            if (i == end_idx)
            {
                fprintf(fp, ">>>");
            }
            putc(code[i], fp);
        }

        if (end_idx == code_len)
        {
            fprintf(fp, ">>>");
        }
    }
    else
    {
        for (size_t i = 0; i < code_len; i++)
        {
            putc(code[i], fp);
        }
        fprintf(fp, "<<<>>>");
    }

    fclose(fp);
}

int find_bad_token(token_t *tokens)
{
    int i = 0;
    while (tokens[i].has_error != true)
        i++;

    return i;
}

void free_table(name_table_t *table)
{
    for (size_t i = 0; i < table->size; i++)
    {
        free(table->names[i]);
        table->names[i] = NULL;
    }

    table->size = 0;
}

int find_or_add_name(name_table_t *table, const char *name)
{
    int id = find_name(*table, name);
    if (id >= 0)
        return id;

    if (table->size >= table->capacity)
        return -1;

    char *copy = strdup(name);

    id = (int)table->size;
    table->names[table->size++] = copy;
    return id;
}