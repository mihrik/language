#include "../h_files/backend.h"

void translate(FILE *fp, node_t *node)
{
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
        default: return;
    }

    if (node->left_child == NULL || node->right_child == NULL)
        return;

    translate(fp, node->left_child);
    translate(fp, node->right_child);

    fprintf (fp, "%s\n", command);
}
