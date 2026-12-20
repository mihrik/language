#include "../../h_files/backend.h"

#define PUSH(...)      fprintf(fp, "PUSH " __VA_ARGS__)
#define POP(...)       fprintf(fp, "POP " __VA_ARGS__)
#define ADD()          fprintf(fp, "ADD\n")
#define RET()          fprintf(fp, "RET\n")
#define SQRT()         fprintf(fp, "SQRT\n")
#define COMMENT(...)   fprintf(fp, __VA_ARGS__)
#define MARK(...)      fprintf(fp, __VA_ARGS__)
#define JMP(...)       fprintf(fp, "JMP " __VA_ARGS__)
#define JE(...)        fprintf(fp, "JE " __VA_ARGS__)
#define CALL(...)      fprintf(fp, "CALL " __VA_ARGS__)
#define OUT(...)       fprintf(fp, "OUT\n")

void translate(FILE *fp, node_t *node, int *frame_size, int *id_equivalent)
{
    static int cycle_cnt = 0;

    if (node == NULL)
        return;

    switch (node->type)
    {
        case NUM: PUSH("%g\n", node->value.number); return;
        case VAR: PUSH("[BX + %d]\n", id_equivalent[node->value.var]); return;
        case OP : translate_operation(fp, node, &cycle_cnt, frame_size, id_equivalent);
        default: return;
    }
}

void translate_if(FILE *fp, node_t *node, int *cycle_cnt, int *frame_size, int *id_equivalent)
{
    int end_mark = (*cycle_cnt)++;

    COMMENT(";----------------------------------------\n");
    COMMENT("\n; ниже (v) начинается IF №%d\n", end_mark);
    COMMENT(";----------------------------------------\n");
    translate(fp, node->left_child, frame_size, id_equivalent);
    PUSH("0\n");
    JE("cycle%d\n", end_mark);
    COMMENT(";----------------------------------------\n");
    COMMENT("; ниже (v) начинается условие №%d\n", end_mark);
    COMMENT(";----------------------------------------\n");
    translate(fp, node->right_child, frame_size, id_equivalent);
    COMMENT(";----------------------------------------\n");
    COMMENT("; выше (/\\) заканчивается условие №%d\n", end_mark);
    COMMENT(";----------------------------------------\n");
    MARK(":cycle%d\n", end_mark);
}

void translate_while(FILE *fp, node_t *node, int *cycle_cnt, int *frame_size, int *id_equivalent)
{
    int first_mark = (*cycle_cnt)++;
    int second_mark = (*cycle_cnt)++;
    COMMENT(";----------------------------------------\n");
    COMMENT("\n; ниже (v) начинается новая итерация WHILE №%d\n", first_mark);
    COMMENT(";----------------------------------------\n");
    MARK(":cycle%d\n", first_mark);
    COMMENT(";----------------------------------------\n");
    COMMENT("; ниже (v) условие вхождения в WHILE №%d\n", first_mark);
    COMMENT(";----------------------------------------\n");
    translate(fp, node->left_child, frame_size, id_equivalent);
    COMMENT(";----------------------------------------\n");
    COMMENT("; выше (/\\) конец условия вхождения в WHILE №%d\n", first_mark);
    COMMENT(";----------------------------------------\n");
    PUSH("0\n");
    JE("cycle%d\n", second_mark);
    COMMENT(";----------------------------------------\n");
    COMMENT("; ниже (v) начинается тело WHILE №%d\n", first_mark);
    COMMENT(";----------------------------------------\n");
    translate(fp, node->right_child, frame_size, id_equivalent);
    COMMENT(";----------------------------------------\n");
    JMP("cycle%d\n", first_mark);
    MARK(":cycle%d\n", second_mark);
}

void translate_call(FILE *fp, node_t *node, int *frame_size, int *id_equivalent)
{
    int func_num = node->left_child->value.var;

    COMMENT("\n; запоминаем начало предыдущего стекового фрейма (v)\n");
    PUSH("BX\n");
    COMMENT("; выгрузка параметров(v)\n");
    COMMENT(";----------------------------------------\n");
    translate(fp, node->right_child, frame_size, id_equivalent);
    COMMENT(";----------------------------------------\n");
    renew_stack_frame(fp, frame_size);
    CALL("func%d\n", func_num);
    COMMENT("; возвращение старого начала стекового фрейма (v)\n");
    COMMENT(";----------------------------------------\n");
    POP("AX\n");
    POP("BX\n");
    PUSH("AX\n");
    COMMENT(";----------------------------------------\n");
}

void translate_def(FILE *fp, node_t *node, int *frame_size)
{
    node_t *op_node = node->left_child;
    int func_num    = op_node->left_child->value.var;
    node_t *params  = op_node->right_child;
    int args_quantity = eval_args(params);

    MARK("\n:func%d\n", func_num);

    int id_equivalent[MAX_NAMES_QUANTITY] = {};
    for (size_t i = 0; i < MAX_NAMES_QUANTITY; i++)
        id_equivalent[i] = -1;

    COMMENT(";----------------------------------------\n");
    COMMENT("; раскладываем аргументы функции №%d\n", func_num);
    COMMENT(";----------------------------------------\n");
    for (size_t i = (size_t)args_quantity; i >= 1; i--)
    {
        POP("[BX + %zu]\n", i - 1);
    }

    int next = 0;
    node_t *help_node = params;

    while (help_node != NULL)
    {
        int id = help_node->left_child->value.var;
        id_equivalent[id] = next++;
        help_node = help_node->right_child;
    }

    *frame_size = args_quantity;
    COMMENT(";----------------------------------------\n");
    COMMENT("; >>>>>> начало тела функции №%d\n", func_num);
    COMMENT(";----------------------------------------\n");
    translate(fp, node->right_child, frame_size, id_equivalent);
    COMMENT(";----------------------------------------\n");
    COMMENT("; >>>>>> конец тела функции №%d\n", func_num);
    COMMENT(";----------------------------------------\n");
}

void translate_ret(FILE *fp, node_t *node, int *frame_size, int *id_equivalent)
{
    translate(fp, node->left_child, frame_size, id_equivalent);
    RET();
}

void translate_assignment(FILE *fp, node_t *node, int *frame_size, int *id_equivalent)
{
    node_t *var = node->left_child;
    if (var == NULL || var->type != VAR || node->right_child == NULL)
        return;

    int id = var->value.var;
    if (id_equivalent[id] == -1)
        id_equivalent[id] = (*frame_size)++;

    translate(fp, node->right_child, frame_size, id_equivalent);

    POP("[BX + %d]\n", id_equivalent[id]);
}

void translate_operation(FILE *fp, node_t *node, int *cycle_cnt, int *frame_size, int *id_equivalent)
{
    const char *command = NULL;

    switch (node->value.op)
    {
        case ADD  : command = "ADD"; break;
        case SUB  : command = "SUB"; break;
        case MUL  : command = "MUL"; break;
        case DIV  : command = "DIV"; break;
        case SQRT : translate(fp, node->left_child, frame_size, id_equivalent); SQRT(); return;
        case PRINT: translate(fp, node->left_child, frame_size, id_equivalent); OUT(); return;
        case PARAM:
        case OPRTN:
        {           translate(fp, node->left_child, frame_size, id_equivalent);
                    translate(fp, node->right_child, frame_size, id_equivalent);
                    return;
        }
        case ASSGN: translate_assignment(fp, node, frame_size, id_equivalent); return;
        case IF   : translate_if(fp, node, cycle_cnt, frame_size, id_equivalent); return;
        case WHILE: translate_while(fp, node, cycle_cnt, frame_size, id_equivalent); return ;
        case CALL : translate_call(fp, node, frame_size, id_equivalent); return;
        case DEF  : translate_def(fp, node, frame_size); return;
        case RET  : translate_ret(fp, node, frame_size, id_equivalent); return;
        default: return;
    }

    if (node->left_child == NULL || node->right_child == NULL)
        return;

    translate(fp, node->left_child, frame_size, id_equivalent);
    translate(fp, node->right_child, frame_size, id_equivalent);

    fprintf (fp, "%s\n", command);
}

void renew_stack_frame(FILE *fp, int *frame_size)
{
    COMMENT("; обновление стекового фрейма для нового вызова\n");
    COMMENT(";----------------------------------------\n");
    PUSH("BX\n");
    PUSH("%d\n", *frame_size);
    ADD();
    POP("BX\n");
    COMMENT(";----------------------------------------\n");
}

int eval_args(node_t *params)
{
    int cnt = 0;
    node_t *node = params;
    if (node != NULL)
        cnt++;
    else
        return 0;

    while (node->right_child != NULL)
    {
        cnt++;
        node = node->right_child;
    }

    return cnt;
}