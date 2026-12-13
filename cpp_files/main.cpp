#include "../h_files/tokenizator.h"
#include "../h_files/dump.h"
#include "../h_files/dsl.h"
#include "../h_files/tree.h"
// readme в язык, в языке принудительное дифференцирование по иксу, икс резервная переменная
    // int x;
    // int y = x^2 + 1;
    // физтех язык , \int, код проги в техе, интеграл - цикл,
int main(int argc, const char * const argv[])
{
    if (argc != 2)
    {
        PRINT_COLOR(EXTRA_RED_, "WRONG ARGC QUANTITY\n");
        return -1;
    }
    char *code = read_code(argv[1]);
    if (code == NULL)
    {
        PRINT_COLOR(EXTRA_RED_, "WRONG FILE NAME\n");
        return -1;
    }

    node_t * root = get_tree(code);
    print_html(root, FNAME, PIC_NAME);
    printf("%d\n", root->value.op);

    tree_dtor(root);
    free(code);

    return 0;
}