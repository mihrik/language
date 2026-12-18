#include "../../h_files/middleend.h"
#include "../../h_files/dump.h"
#include "../../h_files/diff.h"

int main(int argc, const char * const argv[])
{
    if (argc != 2)
    {
        PRINT_COLOR(EXTRA_RED_, "WRONG ARGC QUANTITY\n");
        return -1;
    }

    FILE *fp = fopen(argv[1], "r");

    char *names[MAX_NAMES_QUANTITY] = {};
    name_table_t table = {.names = {}, .size = 0, .capacity = MAX_NAMES_QUANTITY};
    for (size_t i = 0; i < MAX_NAMES_QUANTITY; i++)
    {
        table.names[i] = names[i];
    }

    node_t *node = NULL;
    error_codes err = read_equation_me(fp, &node, NULL, &table);
    bool error = false;

    if (err == SUCCESSFUL_RETURN && node != NULL)
    {
        simplifier(&node, &error);
        print_html(node, &table, FNAME, PIC_NAME);
        fclose(fp);
        fp = fopen("txt_files/simple_tree.txt", "w");
        print_tree(fp, node, &table);
        fclose(fp);
    }


    tree_dtor(node);
    free_table(&table);
}