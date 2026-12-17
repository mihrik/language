#include "../h_files/middleend.h"

error_codes read_equation_me(FILE *fp, node_t *node, node_t *prev_node)
{
    char user_input[MAX_EQUATION_LEN] = {};
    int file_char = 0;
    error_codes err = SUCCESSFUL_RETURN;

    if ((file_char = getc(fp)) == EOF)
        return SUCCESSFUL_RETURN;
    ungetc(file_char, fp);

    node->parent = prev_node;

    while ((file_char = getc(fp)) != '(');
    fscanf(fp, "%[^()]", user_input);

    file_char = getc(fp);

    if ((err = value_analysis_me(user_input, node)) != SUCCESSFUL_RETURN)
        return err;

    if (file_char == EOF)
        return SUCCESSFUL_RETURN;

    if (file_char == '(')
    {
        ungetc(file_char, fp);

        if ((err = nodes_checking_me(node, fp)) != SUCCESSFUL_RETURN)
            return err;

        return SUCCESSFUL_RETURN;
    }

    return SUCCESSFUL_RETURN;
}

bool is_arsign_me(int sign)
{
    bool is_sign = ((sign == '+') || (sign == '-') || (sign == '*') || (sign == '/') || (sign == '^'));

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
    arithmetic_op complex_op = get_complex_op(user_input);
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

error_codes variable_analysis_me(node_t *node)
{
    node->type = VAR;
    node = _VAR(0);

    return SUCCESSFUL_RETURN;
}

error_codes value_analysis_me(char user_input[], node_t *node)
{
    error_codes rtrn = number_analysis_me(user_input, node);

    if  (rtrn == NO_NUMBER_FOUND)
    {
        if ((rtrn = operation_analysis_me(user_input, node)) == NO_OPERATION_FOUND)
        {
            if ((rtrn = variable_analysis_me(node)) == NO_VARIABLE_FOUND)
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
            node->value.op == LN;

    return false;
}

error_codes nodes_checking_me(node_t *node, FILE *fp)
{
    error_codes err = SUCCESSFUL_RETURN;

    if (node->left_child == NULL)
    {
        node->left_child = _NUM(0);
        if ((err = read_equation_me(fp, node->left_child, node)) != SUCCESSFUL_RETURN)
            return err;
    }

    if (node->right_child == NULL)
    {
        node->right_child = _NUM(0);
        if (!is_unary_me(node))
        {
            if ((err = read_equation_me(fp, node->right_child, node)) != SUCCESSFUL_RETURN)
                return err;
        }
    }

    if (getc(fp) != ')')
        return WRONG_TREE_STRUCTURE;

    return SUCCESSFUL_RETURN;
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