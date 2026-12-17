#include "../h_files/tokenizator.h"
#include "../h_files/dump.h"
#include "../h_files/dsl.h"
#include "../h_files/tree.h"
#include "../h_files/middleend.h"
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

    recursive_descend_t rd = {};
    char *names[MAX_NAMES_QUANTITY] = {};
    name_table_t name_table = {.names = names, .size = 0, .capacity = MAX_NAMES_QUANTITY};
    rd.names = &name_table;

    char *code = read_code(argv[1]);
    if (code == NULL)
    {
        PRINT_COLOR(EXTRA_RED_, "WRONG FILE NAME\n");
        return -1;
    }
    rd.code = code;

    bool has_error = false;
    token_t *tokens = get_tokens(code, &has_error);
    if (has_error)
    {
        PRINT_COLOR(EXTRA_RED_, "ОШИБКА ТОКЕНИЗАЦИИ, ДЛЯ ДОПОЛНИТЕЛЬНОЙ ИНФОРМАЦИИ ПОСМОТРИТЕ logfile.log\n");
        create_log(code, tokens);
        free_tokens(tokens, strlen(code) + 1);
        free(code);
        return -1;
    }
    rd.tokens = tokens;

    node_t * root = get_tree(&rd);
    if (root == NULL)
    {
        PRINT_COLOR(EXTRA_RED_, "ОШИБКА ПАРСИНГА, ДЛЯ ДОПОЛНИТЕЛЬНОЙ ИНФОРМАЦИИ ПОСМОТРИТЕ logfile.log\n");
        create_log(code, tokens);
        free_table(&name_table);
        free_tokens(tokens, strlen(code) + 1);
        free(code);
        return -1;

    }
    print_html(root, name_table, FNAME, PIC_NAME);

    FILE *fp = fopen("tree.txt", "w");
    print_tree(fp, root, rd.names);
    fclose(fp);
    node_t *node = _NUM(0);
    fp = fopen("tree.txt", "r");
    read_equation_me(fp, &node, NULL);
    print_html(node, name_table, FNAME, PIC_NAME);
    fclose(fp);

    tree_dtor(root);
    tree_dtor(node);
    for (size_t i = 0; i < name_table.size; i++)
    {
        free(name_table.names[i]);
    }
    free_tokens(tokens, strlen(code) + 1);
    free(code);

    return 0;
}