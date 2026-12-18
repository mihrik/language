#include "../h_files/backend.h"

void translate(FILE *fp, node_t *node)
{
    static int cycle_cnt = 0;

    if (node == NULL)
        return;

    switch (node->type)
    {
        case NUM: fprintf(fp, "PUSH %g\n", node->value.number); return;
        case VAR: fprintf(fp, "PUSH [%d]\n", (int)node->value.var); return;
        case OP : break;
        default: return;
    }

    const char *command = NULL;

    switch (node->value.op)
    {
        case ADD  : command = "ADD"; break;
        case SUB  : command = "SUB"; break;
        case MUL  : command = "MUL"; break;
        case DIV  : command = "DIV"; break;
        case PARAM:
        case OPRTN: translate(fp, node->left_child); translate(fp, node->right_child); return;
        case ASSGN:
        {
            node_t *var = node->left_child;
            if (var == NULL || var->type != VAR || node->right_child == NULL)
                return;

            translate(fp, node->right_child);
            fprintf(fp, "POP [%d]\n", (int)var->value.var);
            return;
        }
        case IF:
        {
            translate(fp, node->left_child);
            fprintf(fp, "PUSH 0\n");
            fprintf(fp, "JE cycle%d\n", cycle_cnt);
            translate(fp, node->right_child);
            fprintf(fp, ":cycle%d\n", cycle_cnt++);
            return;
        }
        case WHILE:
        {
            int first_mark = cycle_cnt++;
            int second_mark = cycle_cnt++;
            fprintf(fp, ":cycle%d\n", first_mark);
            translate(fp, node->left_child);
            fprintf(fp, "PUSH 0\n");
            fprintf(fp, "JE cycle%d\n", second_mark);
            translate(fp, node->right_child);
            fprintf(fp, "JMP cycle%d\n", first_mark);
            fprintf(fp, ":cycle%d\n", second_mark);
            return;
        }
        case CALL:
        {
            int func_num = node->left_child->value.var;
            translate(fp, node->right_child);
            fprintf(fp, "CALL func%d\n", func_num);
            return;
        }
        case DEF:
        {
            int func_num = node->left_child->value.var;
            fprintf(fp, ":func%d\n", func_num);
            translate(fp, node->right_child);
            return;
        }
        case RET:
        {
            translate(fp, node->left_child);
            fprintf(fp, "OUT\n");
            fprintf(fp, "HLT\n");
            fprintf(fp, "RET\n");
            return;
        }
        default: return;
    }

    if (node->left_child == NULL || node->right_child == NULL)
        return;

    translate(fp, node->left_child);
    translate(fp, node->right_child);

    fprintf (fp, "%s\n", command);
}