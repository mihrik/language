#include "../../h_files/backend.h"
#include "../../h_files/middleend.h"

int main(int argc, const char * const argv[])
{
    if (argc != 2)
    {
        PRINT_COLOR(EXTRA_RED_, "WRONG ARGC QUANTITY\n");
        return -1;
    }

    FILE *fp = fopen(argv[1], "r");

    char *names[MAX_NAMES_QUANTITY] = {};
    name_table_t table = {.names = names, .size = 0, .capacity = MAX_NAMES_QUANTITY};

    node_t *node = NULL;
    read_equation_me(fp, &node, NULL, &table);
    fclose(fp);

    fp = fopen("program.asm", "w");
    translate(fp, node);

    fclose(fp);
    tree_dtor(node);
    free_table(&table);

    return 0;
}