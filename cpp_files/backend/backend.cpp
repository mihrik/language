#include "../../h_files/backend.h"

void translate(FILE *fp, node_t *node, int *frame_size)
{
    static int cycle_cnt = 0;

    if (node == NULL)
        return;

    switch (node->type)
    {
        case NUM: fprintf(fp, "PUSH %g\n", node->value.number); return;
        case VAR: fprintf(fp, "PUSH [BX + %d]\n", (int)node->value.var); return;
        case OP : translate_operation(fp, node, &cycle_cnt, frame_size);
        default: return;
    }
}

void translate_if(FILE *fp, node_t *node, int *cycle_cnt, int *frame_size)
{
    int end_mark = (*cycle_cnt)++;

    translate(fp, node->left_child, frame_size);
    fprintf(fp, "PUSH 0\n");
    fprintf(fp, "JE cycle%d\n", end_mark);
    translate(fp, node->right_child, frame_size);
    fprintf(fp, ":cycle%d\n", end_mark);
}
// TODO dsl, comments
void translate_while(FILE *fp, node_t *node, int *cycle_cnt, int *frame_size)
{
    int first_mark = (*cycle_cnt)++;
    int second_mark = (*cycle_cnt)++;
    fprintf(fp, ":cycle%d\n", first_mark);
    translate(fp, node->left_child, frame_size);
    fprintf(fp, "PUSH 0\n");
    fprintf(fp, "JE cycle%d\n", second_mark);
    translate(fp, node->right_child, frame_size);
    fprintf(fp, "JMP cycle%d\n", first_mark);
    fprintf(fp, ":cycle%d\n", second_mark);
}

void translate_call(FILE *fp, node_t *node, int *frame_size)
{
    int func_num = node->left_child->value.var;

    fprintf(fp, "PUSH BX\n");
    translate(fp, node->right_child, frame_size);
    renew_stack_frame(fp, frame_size);
    fprintf(fp, "CALL func%d\n", func_num);
    fprintf(fp, "POP AX\n");
    fprintf(fp, "POP BX\n");
    fprintf(fp, "PUSH AX\n");
}

void translate_def(FILE *fp, node_t *node, int *frame_size)
{
    node_t *op_node = node->left_child;
    int func_num    = op_node->left_child->value.var;
    node_t *params  = op_node->right_child;
    int args_quantity = eval_args(params);

    fprintf(fp, ":func%d\n", func_num);

    for (size_t i = args_quantity; i >= 1; i--)
    {
        fprintf(fp, "POP [BX + %zu]\n", i);
    }

    *frame_size = args_quantity;
    translate(fp, node->right_child, frame_size);
}

void translate_ret(FILE *fp, node_t *node, int *frame_size)
{
    translate(fp, node->left_child, frame_size);
    fprintf(fp, "RET\n");
}

void translate_assignment(FILE *fp, node_t *node, int *frame_size)
{
    node_t *var = node->left_child;
    if (var == NULL || var->type != VAR || node->right_child == NULL)
        return;

    translate(fp, node->right_child, frame_size);
    (*frame_size)++;

    fprintf(fp, "POP [BX + %d]\n", (int)var->value.var);
}

void translate_operation(FILE *fp, node_t *node, int *cycle_cnt, int *frame_size)
{
    const char *command = NULL;

    switch (node->value.op)
    {
        case ADD  : command = "ADD"; break;
        case SUB  : command = "SUB"; break;
        case MUL  : command = "MUL"; break;
        case DIV  : command = "DIV"; break;
        case PARAM:
        case OPRTN: translate(fp, node->left_child, frame_size); translate(fp, node->right_child, frame_size); return;
        case ASSGN: translate_assignment(fp, node, frame_size); return;
        case IF   : translate_if(fp, node, cycle_cnt, frame_size); return;
        case WHILE: translate_while(fp, node, cycle_cnt, frame_size); return ;
        case CALL : translate_call(fp, node, frame_size); return;
        case DEF  : translate_def(fp, node, frame_size); return;
        case RET  : translate_ret(fp, node, frame_size); return;
        default: return;
    }

    if (node->left_child == NULL || node->right_child == NULL)
        return;

    translate(fp, node->left_child, frame_size);
    translate(fp, node->right_child, frame_size);

    fprintf (fp, "%s\n", command);
}

void renew_stack_frame(FILE *fp, int *frame_size)
{
    fprintf(fp, "PUSH BX\n");
    fprintf(fp, "PUSH %d\n", frame_size);
    fprintf(fp, "ADD\n");
    fprintf(fp, "POP BX\n");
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