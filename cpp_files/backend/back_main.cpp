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
    name_table_t table = {.names = {}, .size = 0, .capacity = MAX_NAMES_QUANTITY};
    for (size_t i = 0; i < MAX_NAMES_QUANTITY; i++)
    {
        table.names[i] = names[i];
    }

    node_t *node = NULL;
    read_equation_me(fp, &node, NULL, &table);
    fclose(fp);

    int main_id = find_name(table, "main");
    if (main_id == -1)
    {
        PRINT_COLOR(EXTRA_RED_, "MAIN FUNC ABSENCE\n");
        return -1;
    }

    fp = fopen("txt_files/program.asm", "w");
    fprintf(fp, "CALL func%d\nOUT\nHLT\n", main_id);
    int frame_size = 0;
    translate(fp, node, &frame_size, NULL);

    fclose(fp);
    tree_dtor(node);
    free_table(&table);

    return 0;
}