#include "../../h_files/middleend.h"

error_codes read_child_me(FILE *fp, node_t **child, node_t *parent, name_table_t *names)
{
    if (getc(fp) != '(')
        return WRONG_TREE_STRUCTURE;

    error_codes err = read_equation_me(fp, child, parent, names);
    if (err != SUCCESSFUL_RETURN)
        return err;

    if (getc(fp) != ')')
        return WRONG_TREE_STRUCTURE;

    return SUCCESSFUL_RETURN;
}

error_codes read_equation_me(FILE *fp, node_t **out, node_t *prev_node, name_table_t *names)
{
    char value[MAX_EQUATION_LEN] = {};
    size_t len = 0;
    int ch = getc(fp);

    while (ch != EOF && ch != '(' && ch != ')')
    {
        if (len + 1 >=  sizeof(value))
            return WRONG_INPUT;

        value[len++] = (char)ch;
        ch = getc(fp);
    }

    if (ch != EOF)
        ungetc(ch, fp);

    if (len == 0)
        return WRONG_TREE_STRUCTURE;

    if (strcmp(value, "NULL") == 0)
    {
        *out = NULL;
        return SUCCESSFUL_RETURN;
    }

    node_t *node = _NUM(0);
    node->parent = prev_node;
    error_codes err = value_analysis_me(value, node, names);

    if (err == SUCCESSFUL_RETURN && node->type == OP)
    {
        err = read_child_me(fp, &node->left_child, node, names);
        if (err == SUCCESSFUL_RETURN)
            err = read_child_me(fp, &node->right_child, node, names);
    }
    if (err != SUCCESSFUL_RETURN)
    {
        tree_dtor(node);
        return err;
    }

    *out = node;
    return SUCCESSFUL_RETURN;
}


bool is_arsign_me(int sign)
{
    bool is_sign = ((sign == '=') || (sign == '+') || (sign == '-') || (sign == '*') || (sign == '/') || (sign == '^'));

    return is_sign;
}

arithmetic_op get_op_me(int op)
{
    switch (op)
    {
        case '+': return ADD;
        case '-': return SUB;
        case '*': return MUL;
        case '/': return DIV;
        case '^': return EXP;
        case '=': return ASSGN;
        default : return UKS;
    }

    return UKS;
}

static const int MAX_OPERATION_NAME_LEN = 10;

typedef struct identify_me
{
    const char name[MAX_OPERATION_NAME_LEN];
    arithmetic_op op;
} identify_me;

static identify_me operations[] =
{
    {.name = "log"               , .op = LOG   },
    {.name = "cos"               , .op = COS   },
    {.name = "sin"               , .op = SIN   },
    {.name = "tan"               , .op = TAN   },
    {.name = "cot"               , .op = COT   },
    {.name = "arcsin"            , .op = ARCSIN},
    {.name = "arccos"            , .op = ARCCOS},
    {.name = "arctan"            , .op = ARCTAN},
    {.name = "arccot"            , .op = ARCCOT},
    {.name = "th"                , .op = TH    },
    {.name = "cth"               , .op = CTH   },
    {.name = "sh"                , .op = SH    },
    {.name = "ch"                , .op = CH    },
    {.name = "ln"                , .op = LN    },
    {.name = "if"                , .op = IF    },
    {.name = "while"             , .op = WHILE },
    {.name = "for"               , .op = FOR   },
    {.name = "call"              , .op = CALL  },
    {.name = "def"               , .op = DEF   },
    {.name = "return"            , .op = RET   },
    {.name = "op"                , .op = OPRTN },
    {.name = "param"             , .op = PARAM },
    {.name = "init"              , .op = INIT  },
    {.name = "sqrt"              , .op = SQRT  },
    {.name = "print"             , .op = PRINT }
};

arithmetic_op get_complex_op_me(const char user_input[])
{
    for (size_t i = 0; i < sizeof(operations) / sizeof(identify_me); i++)
    {
        if (strcmp(user_input, operations[i].name) == 0)
            return operations[i].op;
    }

    return UKS;
}

error_codes number_analysis_me(char user_input[], node_t *node)
{
    char *endptr = user_input;
    double number = 0;
    number = strtod(user_input, &endptr);

    if (endptr != user_input || (user_input[0] == 'e' && user_input[1] == '\0'))
    {
        if (*endptr != '\0' && !(user_input[0] == 'e' && user_input[1] == '\0'))
        {
            PRINT_COLOR(EXTRA_RED_, "%s не является корректным числовым вводом\n", user_input);
            return WRONG_INPUT;
        }
        else if ((user_input[0] == 'e' && user_input[1] == '\0'))
        {
            node->value.number = exp(1);
            node->type = NUM;
            return SUCCESSFUL_RETURN;
        }
        else
        {
            node->value.number = number;
            node->type = NUM;
            return SUCCESSFUL_RETURN;
        }
    }

    return NO_NUMBER_FOUND;
}

error_codes operation_analysis_me(char user_input[], node_t *node)
{
    arithmetic_op complex_op = get_complex_op_me(user_input);
    if (is_arsign_me(user_input[0]) || complex_op != UKS)
    {
        if (user_input[1] == '\0')
        {
            node->value.op = get_op_me(user_input[0]);
            node->type = OP;

            return SUCCESSFUL_RETURN;
        }
        else if (complex_op != UKS)
        {
            node->value.op = complex_op;
            node->type = OP;

            return SUCCESSFUL_RETURN;
        }
        else
        {
            PRINT_COLOR(EXTRA_RED_, "%s не является корректной арифметической операцией\n", user_input);
            return WRONG_INPUT;
        }
    }

    return NO_OPERATION_FOUND;
}

error_codes variable_analysis_me(const char *name, node_t *node, name_table_t *names)
{
    int id = find_or_add_name_me(names, name, ANY);
    if (id < 0)
        return WRONG_INPUT;

    node->type = VAR;
    node->value.var = (int)id;

    return SUCCESSFUL_RETURN;
}

error_codes value_analysis_me(char user_input[], node_t *node, name_table_t *names)
{
    error_codes rtrn = number_analysis_me(user_input, node);

    if  (rtrn == NO_NUMBER_FOUND)
    {
        if ((rtrn = operation_analysis_me(user_input, node)) == NO_OPERATION_FOUND)
        {
            if ((rtrn = variable_analysis_me(user_input, node, names)) == NO_VARIABLE_FOUND)
            {
                PRINT_COLOR(EXTRA_RED_, "%s не является корректным вводом\n", user_input);
                return WRONG_INPUT;
            }
            return rtrn;
        }
        else
        {
            return rtrn;
        }
    }
    else
        return rtrn;

    return SUCCESSFUL_RETURN;
}

bool is_unary_me(node_t *node)
{
    if (is_op_me(node))
        return node->value.op == COS || node->value.op == SIN || node->value.op == TAN || node->value.op == COT ||
            node->value.op == ARCCOS || node->value.op == ARCSIN || node->value.op == ARCTAN || node->value.op == ARCCOT
            || node->value.op == SH || node->value.op == CH || node->value.op == TH || node->value.op == CTH ||
            node->value.op == LN || node->value.op == SQRT;

    return false;
}

bool is_num_me(node_t *node)
{
    return node->type == NUM;
}

bool is_op_me(node_t *node)
{
    return node->type == OP;
}

bool node_is_number_me(node_t *node, double num)
{
    return node->type == NUM && is_zero(node->value.number - num);
}

int find_or_add_name_me(name_table_t *table, const char *name, get_var_mode mode)
{
    int id = find_name(*table, name);

    if (id >= 0)
    {
        if (mode == STRT)
            return -1;
        else
            return id;
    }
    if (id < 0 && mode == CHNG)
        return -1;

    if (table->size >= table->capacity)
        return -1;

    char *copy = strdup(name);

    id = (int)table->size;
    table->names[table->size++] = copy;
    return id;
}