#include "../../h_files/backend.h"

void translate(FILE *fp, node_t *node, int *frame_size, int *id_equivalent)
{
    static int cycle_cnt = 0;

    if (node == NULL)
        return;

    switch (node->type)
    {
        case NUM: fprintf(fp, "PUSH %g\n", node->value.number); return;
        case VAR: fprintf(fp, "PUSH [BX + %d]\n", id_equivalent[node->value.var]); return;
        case OP : translate_operation(fp, node, &cycle_cnt, frame_size, id_equivalent);
        default: return;
    }
}

void translate_if(FILE *fp, node_t *node, int *cycle_cnt, int *frame_size, int *id_equivalent)
{
    int end_mark = (*cycle_cnt)++;

    fprintf(fp, ";----------------------------------------\n");
    fprintf(fp, "\n; ниже (v) начинается IF №%d\n", end_mark);
    fprintf(fp, ";----------------------------------------\n");
    translate(fp, node->left_child, frame_size, id_equivalent);
    fprintf(fp, "PUSH 0\n");
    fprintf(fp, "JE cycle%d\n", end_mark);
    fprintf(fp, ";----------------------------------------\n");
    fprintf(fp, "; ниже (v) начинается условие №%d\n", end_mark);
    fprintf(fp, ";--------------------------------------\n");
    translate(fp, node->right_child, frame_size, id_equivalent);
    fprintf(fp, ";--------------------------------------\n");
    fprintf(fp, "; выше (/\\) заканчивается условие №%d\n", end_mark);
    fprintf(fp, ";----------------------------------------\n");
    fprintf(fp, ":cycle%d\n", end_mark);
}
// TODO dsl, comments
void translate_while(FILE *fp, node_t *node, int *cycle_cnt, int *frame_size, int *id_equivalent)
{
    int first_mark = (*cycle_cnt)++;
    int second_mark = (*cycle_cnt)++;
    fprintf(fp, ";----------------------------------------\n");
    fprintf(fp, "\n; ниже (v) начинается новая итерация WHILE №%d\n", first_mark);
    fprintf(fp, ";----------------------------------------\n");
    fprintf(fp, ":cycle%d\n", first_mark);
    fprintf(fp, ";----------------------------------------\n");
    fprintf(fp, "; ниже (v) условие вхождения в WHILE №%d\n", first_mark);
    fprintf(fp, ";----------------------------------------\n");
    translate(fp, node->left_child, frame_size, id_equivalent);
    fprintf(fp, ";----------------------------------------\n");
    fprintf(fp, "; выше (/\\) конец условия вхождения в WHILE №%d\n", first_mark);
    fprintf(fp, ";----------------------------------------\n");
    fprintf(fp, "PUSH 0\n");
    fprintf(fp, "JE cycle%d\n", second_mark);
    fprintf(fp, ";----------------------------------------\n");
    fprintf(fp, "; ниже (v) начинается тело WHILE №%d\n", first_mark);
    fprintf(fp, ";----------------------------------------\n");
    translate(fp, node->right_child, frame_size, id_equivalent);
    fprintf(fp, ";----------------------------------------\n");
    fprintf(fp, "JMP cycle%d\n", first_mark);
    fprintf(fp, ":cycle%d\n", second_mark);
}

void translate_call(FILE *fp, node_t *node, int *frame_size, int *id_equivalent)
{
    int func_num = node->left_child->value.var;

    fprintf(fp, "\n; запоминаем начало предыдущего стекового фрейма (v)\n");
    fprintf(fp, "PUSH BX\n");
    fprintf(fp, "; выгрузка параметров(v)\n");
    fprintf(fp, ";----------------------------------------\n");
    translate(fp, node->right_child, frame_size, id_equivalent);
    fprintf(fp, ";----------------------------------------\n");
    renew_stack_frame(fp, frame_size);
    fprintf(fp, "CALL func%d\n", func_num);
    fprintf(fp, "; возвращение старого начала стекового фрейма (v)\n");
    fprintf(fp, ";----------------------------------------\n");
    fprintf(fp, "POP AX\n");
    fprintf(fp, "POP BX\n");
    fprintf(fp, "PUSH AX\n");
    fprintf(fp, ";----------------------------------------\n");
}

void translate_def(FILE *fp, node_t *node, int *frame_size)
{
    node_t *op_node = node->left_child;
    int func_num    = op_node->left_child->value.var;
    node_t *params  = op_node->right_child;
    int args_quantity = eval_args(params);

    fprintf(fp, "\n:func%d\n", func_num);

    int id_equivalent[MAX_NAMES_QUANTITY] = {};
    for (size_t i = 0; i < MAX_NAMES_QUANTITY; i++)
        id_equivalent[i] = -1;

    fprintf(fp, ";----------------------------------------\n");
    fprintf(fp, "; раскладываем аргументы функции №%d\n", func_num);
    fprintf(fp, ";----------------------------------------\n");
    for (size_t i = (size_t)args_quantity; i >= 1; i--)
    {
        fprintf(fp, "POP [BX + %zu]\n", i - 1);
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
    fprintf(fp, ";----------------------------------------\n");
    fprintf(fp, "; >>>>>> начало тела функции №%d\n", func_num);
    fprintf(fp, ";----------------------------------------\n");
    translate(fp, node->right_child, frame_size, id_equivalent);
    fprintf(fp, ";----------------------------------------\n");
    fprintf(fp, "; >>>>>> конец тела функции №%d\n", func_num);
    fprintf(fp, ";----------------------------------------\n");
}

void translate_ret(FILE *fp, node_t *node, int *frame_size, int *id_equivalent)
{
    translate(fp, node->left_child, frame_size, id_equivalent);
    fprintf(fp, "RET\n");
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

    fprintf(fp, "POP [BX + %d]\n", id_equivalent[id]);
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
    fprintf(fp, "; обновление стекового фрейма для нового вызова\n");
    fprintf(fp, ";----------------------------------------\n");
    fprintf(fp, "PUSH BX\n");
    fprintf(fp, "PUSH %d\n", *frame_size);
    fprintf(fp, "ADD\n");
    fprintf(fp, "POP BX\n");
    fprintf(fp, ";----------------------------------------\n");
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