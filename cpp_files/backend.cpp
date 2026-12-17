#include "../h_files/backend.h"

void translate(FILE *fp, node_t *node)
{
    if (node == NULL)
        return;

    switch (node->type)
    {
        case ADD:
        {
            translate(fp, node->left_child); translate(fp, node->left_child); fprintf(fp, "ADD\n");
            break;
        }
        case SUB:
        {
            translate(fp, node->left_child); translate(fp, node->left_child); fprintf(fp, "SUB\n");
            break;
        }
        case MUL:
        {
            translate(fp, node->left_child); translate(fp, node->left_child); fprintf(fp, "MUL\n");
            break;
        }
        case DIV:
        {
            translate(fp, node->left_child); translate(fp, node->left_child); fprintf(fp, "DIV\n");
            break;
        }
        case ASSGN:
        {
            translate(fp, node->right_child); fprintf(fp, "\nPUSH "); translate(fp, node->left_child); fprintf(fp, "\n");
            break;
        }
        case
    }
}
