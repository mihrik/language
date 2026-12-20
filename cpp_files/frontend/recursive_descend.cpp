#include "../../h_files/special_types.h"
#include "../../h_files/dsl.h"
#include "../../h_files/tree.h"

#define GET_OBR_(...) {\
    if (!is_op(rd->tokens, rd->idx, OBR))\
    {\
        __VA_ARGS__\
        PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ '('\n");\
        return syntax_error(rd);\
    }\
    rd->idx++;\
}

#define GET_CBR_(...) {\
    if (!is_op(rd->tokens, rd->idx, CBR))\
    {\
        __VA_ARGS__\
        PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ ')'\n");\
        return syntax_error(rd);\
    }\
    rd->idx++;\
}

#define GET_FIGOBR_(...) {\
    if (!is_op(rd->tokens, rd->idx, FIGOBR))\
    {\
        __VA_ARGS__\
        PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ '}'\n");\
        return syntax_error(rd);\
    }\
    rd->idx++;\
}

#define GET_FIGCBR_(...) {\
    if (!is_op(rd->tokens, rd->idx, FIGCBR))\
    {\
        __VA_ARGS__\
        PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ '{'\n");\
        return syntax_error(rd);\
    }\
    rd->idx++;\
}

#define GET_RET_(...) {\
    if (!is_op(rd->tokens, rd->idx, RET))\
    {\
        __VA_ARGS__\
        PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ RETURN\n");\
        printf("var = %d\n", rd->tokens[rd->idx].node->value.op);\
        return syntax_error(rd);\
    }\
    rd->idx++;\
}

#define GET_END_(...) {\
    if (!is_op(rd->tokens, rd->idx, END))\
    {\
        __VA_ARGS__\
        PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ ';'\n");\
        return syntax_error(rd);\
    }\
    rd->idx++;\
}

#define GET_PRINT_(...) {\
    if (!is_op(rd->tokens, rd->idx, PRINT))\
    {\
        __VA_ARGS__\
        PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ PRINT\n");\
        return syntax_error(rd);\
    }\
    rd->idx++;\
}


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

    node = get_call(rd);
    if (node != NULL)
    {
        GET_END_(tree_dtor(node);)
        node->right_child = get_statement(rd);
        if (rd->has_error)
        {
            tree_dtor(node);
            return NULL;
        }
        return node;
    }

    if (is_op(rd->tokens, rd->idx, RET))
    {
        GET_RET_()
        node_t *expr = get_add_sub(rd);
        if (expr == NULL)
        {
            return NULL;
        }
        GET_END_()
        return _OP(_RET(expr), NULL);
    }

    node = get_print(rd);
    if (node != NULL)
    {
        GET_END_(tree_dtor(node);)
        node->right_child = get_statement(rd);
        if (rd->has_error)
        {
            tree_dtor(node);
            return NULL;
        }
        return node;
    }

    node = get_while(rd);
    if (node != NULL)
        return node;

    node = get_for(rd);
    if (node != NULL)
        return node;

    node = get_assignment(rd);
    if (node != NULL)
        return node;

    node = get_init(rd);

    return node;
}

node_t * get_print(recursive_descend_t *rd)
{
    node_t *to_print = NULL;

    if (is_op(rd->tokens, rd->idx, PRINT))
    {
        rd->idx++;
        GET_OBR_()

        to_print = get_add_sub(rd);
        if (to_print == NULL)
        {
            PRINT_COLOR(EXTRA_RED_, "ЧТО ПЕЧАТАТЬ?\n");
            return syntax_error(rd);
        }

        GET_CBR_()

        node_t *print = _OP(_PRINT(to_print), NULL);

        return print;
    }

    return NULL;
}

node_t * get_call(recursive_descend_t *rd)
{
    node_t *name = NULL;
    node_t *params = NULL;

    if (is_op(rd->tokens, rd->idx, CALL))
    {
        rd->idx++;
        GET_OBR_()

        name = get_variable_rd(rd, ANY);
        if (name == NULL)
        {
            PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ ИМЕНИ ВЫЗЫВАЕМОЙ ФУНКЦИИ\n");
            return syntax_error(rd);
        }

        GET_CBR_(tree_dtor(name);)
        GET_OBR_(tree_dtor(name);)

        params = get_params(rd, CALL_M);
        if (rd->has_error)
        {
            tree_dtor(name);
            return NULL;
        }

        GET_CBR_(tree_dtor(name); tree_dtor(params);)

        node_t *call = _OP(_CALL(name, params), NULL);

        return call;
    }

    return NULL;
}

node_t *get_params(recursive_descend_t *rd, get_params_mode mode)
{
    node_t *params = NULL;
    node_t *param_node = NULL;

    if (!is_op(rd->tokens, rd->idx, CBR))
    {
        bool has_end = false;

        do
        {
            node_t *par = NULL;
            if (mode == CALL_M)
                par = get_add_sub(rd);
            else
                par = get_variable_rd(rd, STRT);
            if (par == NULL)
            {
                tree_dtor(params);
                PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ ПАРАМЕТРА ВЫЗОВА ФУНКЦИИ\n");
                return syntax_error(rd);
            }

            node_t *next = _PARAM(par, NULL);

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
    node_t *params = NULL;
    node_t *definition = NULL;

    if (is_op(rd->tokens, rd->idx, DEF))
    {
        enter_visibility(rd, FUNC_TYPE);
        rd->idx++;

        GET_OBR_()

        name = get_variable_rd(rd, ANY);
        if (name == NULL)
        {
            PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ ИМЕНИ ФУНКЦИИ ОПРЕДЕЛЕНИЯ\n");
            return syntax_error(rd);
        }

        GET_CBR_(tree_dtor(name);)
        GET_OBR_(tree_dtor(name);)

        params = get_params(rd, DEF_M);
        if (rd->has_error)
        {
            tree_dtor(name);
            PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВУЮТ АРГУМЕНТЫ ОПРЕДЕЛЕНИЯ ФУНКЦИИ\n");
            return syntax_error(rd);
        }

        GET_CBR_(tree_dtor(params); tree_dtor(name);)

        node_t *inner_part = _OP(name, params);

        GET_FIGOBR_(tree_dtor(inner_part);)

        definition = get_statement(rd);
        if (rd->has_error)
        {
            tree_dtor(inner_part);
            tree_dtor(definition);
            return syntax_error(rd);
        }

        GET_FIGCBR_(tree_dtor(inner_part); tree_dtor(definition);)

        op_node = _OP(NULL, NULL);

        op_node->left_child = _DEF(inner_part, definition);
        quit_visibility(rd);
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
        enter_visibility(rd, IF_TYPE);
        rd->idx++;

        GET_OBR_()

        init = get_init(rd);
        if (init == NULL)
        {
            PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ ПЕРЕМЕННОЙ ПОДСЧЕТА В FOR\n");
            return syntax_error(rd);
        }

        lim = get_add_sub(rd);
        if (lim == NULL)
        {
            PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ ГРАНИЦЫ ИЗМЕНЕНИЯ ПЕРЕМЕННОЙ ПОДСЧЕТА В FOR\n");
            tree_dtor(init);
            return syntax_error(rd);
        }
        GET_END_(tree_dtor(lim); tree_dtor(init);)


        incr = get_assignment(rd);
        if (incr == NULL)
        {
            tree_dtor(init);
            tree_dtor(lim);
            PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ ЗНАЧЕНИЯ ИЗМЕНЕНИЯ ПЕРЕМЕННОЙ ПОДСЧЕТА В FOR\n");
            return syntax_error(rd);
        }

        GET_CBR_(tree_dtor(init); tree_dtor(lim); tree_dtor(incr);)
        GET_FIGOBR_(tree_dtor(init); tree_dtor(lim); tree_dtor(incr);)

        tasks = get_statement(rd);

        if (tasks == NULL)
        {
            tree_dtor(init);
            tree_dtor(lim);
            tree_dtor(incr);
            PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ ЗАДАЧ FOR\n");
            return syntax_error(rd);
        }
        GET_FIGCBR_(tree_dtor(init); tree_dtor(lim); tree_dtor(incr); tree_dtor(tasks);)

        node_t *op1 = _OP(tasks, incr);
        op_node = _OP(NULL, NULL);

        op_node->left_child = init;
        init->right_child = _WHILE(lim, op1);
        quit_visibility(rd);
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
        enter_visibility(rd, IF_TYPE);
        rd->idx++;

        GET_OBR_()

        cond = get_add_sub(rd);
        if (cond == NULL)
        {
            PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ УСЛОВИЯ ПОПАДНИЯ В WHILE\n");
            return syntax_error(rd);
        }

        GET_CBR_(tree_dtor(cond);)
        GET_FIGOBR_(tree_dtor(cond);)

        tasks = get_statement(rd);

        if (tasks == NULL)
        {
            tree_dtor(cond);
            PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ ЗАДАЧ ДЛЯ WHILE\n");
            return syntax_error(rd);
        }

        GET_FIGCBR_(tree_dtor(cond); tree_dtor(tasks);)

        op_node = _OP(NULL, NULL);
        op_node->left_child = _WHILE(cond, tasks);
        quit_visibility(rd);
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
        enter_visibility(rd, IF_TYPE);
        rd->idx++;

        GET_OBR_()

        cond = get_add_sub(rd);
        if (cond == NULL)
        {
            PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ УСЛОВИЯ ПОПАДЕНИЯ В IF\n");
            return syntax_error(rd);
        }

        GET_CBR_(tree_dtor(cond);)
        GET_FIGOBR_(tree_dtor(cond);)

        tasks = get_statement(rd);
        if (tasks == NULL)
        {
            tree_dtor(cond);
            PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ ЗАДАЧ ДЛЯ IF\n");
            return syntax_error(rd);
        }

        GET_FIGCBR_(tree_dtor(cond); tree_dtor(tasks);)

        op_node = _OP(NULL, NULL);
        op_node->left_child = _IF(cond, tasks);
        quit_visibility(rd);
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

    if ((var = get_variable_rd(rd, CHNG)) != NULL)
    {
        if (!is_op(rd->tokens, rd->idx, ASSGN))
        {
            tree_dtor(var);
            PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ '=' ПРИ ПРИСВАИВАНИИ\n");
            return syntax_error(rd);
        }
        rd->idx++;

        expr = get_add_sub(rd);
        if (expr == NULL)
        {
            tree_dtor(var);
            PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ R-OPERAND ПРИ ПРИСВАИВАНИИ\n");
            return syntax_error(rd);
        }

        GET_END_(tree_dtor(var); tree_dtor(expr);)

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
        case SQRT  : EXEC_OP_(SQRT);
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

node_t * get_init(recursive_descend_t *rd)
{
    node_t *op_node = NULL;
    node_t *var = NULL;
    node_t *expr = NULL;

    if (!is_op(rd->tokens, rd->idx, INIT))
        return NULL;

    rd->idx++;

    if ((var = get_variable_rd(rd, STRT)) != NULL)
    {
        if (!is_op(rd->tokens, rd->idx, ASSGN))
        {
            tree_dtor(var);
            PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ '=' ПРИ ИНИЦИАЛИЗАЦИИ\n");
            return syntax_error(rd);
        }
        rd->idx++;

        expr = get_add_sub(rd);
        if (expr == NULL)
        {
            tree_dtor(var);
            PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ R-OPERAND ПРИ ИНИЦИАЛИЗАЦИИ\n");
            return syntax_error(rd);
        }

        GET_END_(tree_dtor(var); tree_dtor(expr);)

        op_node = _OP(NULL, NULL);
        op_node->left_child = _EQ(var, expr);
        op_node->right_child = get_statement(rd);
        if (rd->has_error)
        {
            tree_dtor(op_node);
            return NULL;
        }
    }
    else
    {
        PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ L-OPERAND ПРИ ИНИЦИАЛИЗАЦИИ\n");
        return syntax_error(rd);
    }

    return op_node;
}

node_t * get_variable_rd(recursive_descend_t *rd, get_var_mode mode)
{
    token_t token = rd->tokens[rd->idx];
    if (token.node == NULL || token.node->type != VAR)
        return NULL;
    const char *start = rd->code + token.start_idx;
    size_t len = token.end_idx - token.start_idx;

    char *name = strndup(start, len);
    if (name == NULL)
        return syntax_error(rd);

    int id = find_or_add_name(rd, name, mode);
    free(name);

    if (id < 0)
    {
        PRINT_COLOR(EXTRA_RED_, "ОШИБОЧНОЕ ИСПОЛЬЗОВАНИЕ ПЕРЕМЕННОЙ\n");
        return syntax_error(rd);
    }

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
        case VAR: return get_variable_rd(rd, CHNG);
        case NUM: return get_num(rd);
        default : return syntax_error(rd);
    }
}

node_t * get_add_sub(recursive_descend_t *rd)
{
    node_t * left_node = get_mul_div(rd);
    if (left_node == NULL)
    {
        PRINT_COLOR(EXTRA_RED_, "НЕВЕРНАЯ ЗАПИСЬ ВЫРАЖЕНИЯ\n");
        return syntax_error(rd);
    }

    while (is_op(rd->tokens, rd->idx, ADD) || is_op(rd->tokens, rd->idx, SUB))
    {
        arithmetic_op op = rd->tokens[rd->idx].node->value.op;
        rd->idx++;

        node_t *right_node = get_mul_div(rd);
        if (right_node == NULL)
        {
            tree_dtor(left_node);
            PRINT_COLOR(EXTRA_RED_, "НЕВЕРНАЯ ЗАПИСЬ ВЫРАЖЕНИЯ\n");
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
    {
        PRINT_COLOR(EXTRA_RED_, "НЕВЕРНАЯ ЗАПИСЬ ВЫРАЖЕНИЯ\n");
        return syntax_error(rd);
    }

    while (is_op(rd->tokens, rd->idx, DIV) || is_op(rd->tokens, rd->idx, MUL))
    {
        arithmetic_op op = rd->tokens[rd->idx].node->value.op;
        rd->idx++;

        node_t * right_node = get_exp(rd);
        if (right_node == NULL)
        {
            tree_dtor(left_node);
            PRINT_COLOR(EXTRA_RED_, "НЕВЕРНАЯ ЗАПИСЬ ВЫРАЖЕНИЯ\n");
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
    {
        PRINT_COLOR(EXTRA_RED_, "НЕВЕРНАЯ ЗАПИСЬ ВЫРАЖЕНИЯ\n");
        return syntax_error(rd);
    }

    if (is_op(rd->tokens, rd->idx, EXP))
    {
        rd->idx++;

        node_t * right_node = get_exp(rd);
        if (right_node == NULL)
        {
            tree_dtor(left_node);
            PRINT_COLOR(EXTRA_RED_, "НЕВЕРНАЯ ЗАПИСЬ ВЫРАЖЕНИЯ\n");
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
        {
            PRINT_COLOR(EXTRA_RED_, "НЕВЕРНОЕ СКОБОЧНОЕ ВЫРАЖЕНИЕ\n");
            return syntax_error(rd);
        }

        if (!is_op(rd->tokens, rd->idx, CBR))
        {
            tree_dtor(node);
            PRINT_COLOR(EXTRA_RED_, "ОТСУТСТВИЕ ЗАКРЫВАЮЩЕЙ СКОБКИ В ВЫРАЖЕНИИ\n");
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
    size_t code_len = strlen(code);

    int bad_token = find_bad_token(tokens, code_len + 1);
    if (bad_token < 0)
    {
        PRINT_COLOR(EXTRA_RED_, "Код ошибки не отмечен\n");
        fclose(fp);
        return;
    }
    token_t token = tokens[bad_token];
    size_t start_idx = token.start_idx;
    size_t end_idx   = token.end_idx;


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
                break;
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

int find_bad_token(token_t *tokens, size_t len)
{
    for (size_t i = 0; i < len; i++)
    {
        if (tokens[i].has_error)
            return (int)i;
    }

    return -1;
}

void free_table(name_table_t *table)
{
    if (table == NULL)
        return;

    for (size_t i = 0; i < table->size; i++)
    {
        free(table->names[i]);
        table->names[i] = NULL;
    }

    table->size = 0;
}

void free_tables(name_table_t *names[])
{
    for (size_t i = 0; i < MAX_NAME_TABLES_QUANTITY; i++)
    {
        free_table(names[i]);
    }
}

int find_or_add_name(recursive_descend_t *rd, const char *name, get_var_mode mode)
{
    if (mode == CHNG)
    {
        for (size_t i = rd->visibilities.size; i > 0; --i)
        {
            int table_id = rd->visibilities.data[i];
            name_table_t *table = rd->names[table_id];

            int id = find_name(*table, name);
            if (id >= 0)
                return MAX_NAMES_QUANTITY * table_id + id;

            if (table->type == FUNC_TYPE)
                break;
        }

        return -1;
    }

    int id = 0;
    int cur_table = rd->visibilities.data[rd->visibilities.size];
    if (mode == ANY)
        cur_table = 0;
    name_table_t *table = rd->names[cur_table];
    id = find_name(*table, name);

    if (id >= 0)
    {
        if (mode == STRT)
            return -1;

        return cur_table * MAX_NAMES_QUANTITY + id;
    }

    if (table->size >= table->capacity)
        return -1;

    char *copy = strdup(name);

    id = (int)table->size;
    table->names[table->size++] = copy;
    return cur_table * MAX_NAMES_QUANTITY + id;
}

error_codes enter_visibility(recursive_descend_t *rd, table_type type)
{
    if (rd->cur_table + 1 == MAX_NAME_TABLES_QUANTITY)
    {
        rd->has_error = true;
        return TOO_MANY_NAMES;
    }
    rd->cur_table++;
    rd->names[rd->cur_table]->type = type;
    STACK_PUSH(&rd->visibilities, rd->cur_table);
    return SUCCESSFUL_RETURN;
}

error_codes quit_visibility(recursive_descend_t *rd)
{
    int rtrn = 0;
    STACK_POP(&rd->visibilities, &rtrn);
    return SUCCESSFUL_RETURN;
}

#undef GET_OBR_
#undef GET_CBR_
#undef GET_FIGOBR_
#undef GET_FIGCBR_
#undef GET_END_