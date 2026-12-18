#include "../../h_files/backend.h"

void translate(FILE *fp, node_t *node)
{
    static int cycle_cnt = 0;

    if (node == NULL)
        return;

    switch (node->type)
    {
        case NUM: fprintf(fp, "PUSH %g\n", node->value.number); return;
        case VAR: fprintf(fp, "PUSH [%d]\n", (int)node->value.var); return;
        case OP : translate_operation(fp, node, &cycle_cnt);
        default: return;
    }
}

void translate_if(FILE *fp, node_t *node, int *cycle_cnt)
{
    translate(fp, node->left_child);
    fprintf(fp, "PUSH 0\n");
    fprintf(fp, "JE cycle%d\n", *cycle_cnt);
    translate(fp, node->right_child);
    fprintf(fp, ":cycle%d\n", (*cycle_cnt)++);
}

void translate_while(FILE *fp, node_t *node, int *cycle_cnt)
{
    int first_mark = (*cycle_cnt)++;
    int second_mark = (*cycle_cnt)++;
    fprintf(fp, ":cycle%d\n", first_mark);
    translate(fp, node->left_child);
    fprintf(fp, "PUSH 0\n");
    fprintf(fp, "JE cycle%d\n", second_mark);
    translate(fp, node->right_child);
    fprintf(fp, "JMP cycle%d\n", first_mark);
    fprintf(fp, ":cycle%d\n", second_mark);
}

void translate_call(FILE *fp, node_t *node)
{
    int func_num = node->left_child->value.var;
    translate(fp, node->right_child);
    fprintf(fp, "CALL func%d\n", func_num);
}

void translate_def(FILE *fp, node_t *node)
{
    int func_num = node->left_child->value.var;
    fprintf(fp, ":func%d\n", func_num);
    translate(fp, node->right_child);
}

void translate_ret(FILE *fp, node_t *node)
{
    translate(fp, node->left_child);
    fprintf(fp, "OUT\n");
    fprintf(fp, "HLT\n");
    fprintf(fp, "RET\n");
}

void translate_assignment(FILE *fp, node_t *node)
{
    node_t *var = node->left_child;
    if (var == NULL || var->type != VAR || node->right_child == NULL)
        return;

    translate(fp, node->right_child);
    fprintf(fp, "POP [%d]\n", (int)var->value.var);
}

void translate_operation(FILE *fp, node_t *node, int *cycle_cnt)
{
    const char *command = NULL;

    switch (node->value.op)
    {
        case ADD  : command = "ADD"; break;
        case SUB  : command = "SUB"; break;
        case MUL  : command = "MUL"; break;
        case DIV  : command = "DIV"; break;
        case PARAM:
        case OPRTN: translate(fp, node->left_child); translate(fp, node->right_child); return;
        case ASSGN: translate_assignment(fp, node); return;
        case IF   : translate_if(fp, node, cycle_cnt); return;
        case WHILE: translate_while(fp, node, cycle_cnt); return ;
        case CALL : translate_call(fp, node); return;
        case DEF  : translate_def(fp, node); return;
        case RET  : translate_ret(fp, node); return;
        default: return;
    }

    if (node->left_child == NULL || node->right_child == NULL)
        return;

    translate(fp, node->left_child);
    translate(fp, node->right_child);

    fprintf (fp, "%s\n", command);
}