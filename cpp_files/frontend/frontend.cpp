#include "../../h_files/tokenizator.h"
#include "../../h_files/dump.h"
#include "../../h_files/dsl.h"
#include "../../h_files/tree.h"

// readme в язык, в языке принудительное дифференцирование по иксу, икс резервная переменная
    // int x;
    // int y = x^2 + 1;
    // физтех язык , \int, код проги в техе, интеграл - цикл,
    // TODO отказываемся от _, второй проход лексера, (3)соединяет лексемы: halyava + ne + budet -> halyava_ne_budet, потом синтаксан работает с halyava_ne_budet как и было
    // TODO отразить в ридми, (2)Print, можно остановиться после ошибки, (1) strcmp ищи другую todo, кросстрансляция
int main(int argc, const char * const argv[])
{   // аргументы через оперативку var x
    if (argc != 2)
    {
        PRINT_COLOR(EXTRA_RED_, "WRONG ARGC QUANTITY\n");
        return -1;
    }

    recursive_descend_t rd = {};
    name_table_t names[MAX_NAME_TABLES_QUANTITY] = {};
    for (size_t i = 0; i < MAX_NAME_TABLES_QUANTITY; i++)
    {
        rd.names[i] = &names[i];
        names[i].capacity = MAX_NAMES_QUANTITY;
    }
    STACK_CTOR(&rd.visibilities, 10, "visibilities", __FILE__, __func__, __LINE__);
    rd.cur_table = 0;
    rd.names[0]->type = GLOBAL;
    rd.names[0]->capacity = MAX_NAMES_QUANTITY;
    STACK_PUSH(&rd.visibilities, 0);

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
        STACK_DTOR(&rd.visibilities, SUCCESSFUL_RETURN);
        free_tokens(tokens, strlen(code) + 1);
        free(code);
        return -1;
    }
    tokens = second_pass(tokens, code, strlen(code));
    rd.tokens = tokens;

    node_t * root = get_tree(&rd);
    if (root == NULL)
    {
        PRINT_COLOR(EXTRA_RED_, "ОШИБКА ПАРСИНГА, ДЛЯ ДОПОЛНИТЕЛЬНОЙ ИНФОРМАЦИИ ПОСМОТРИТЕ logfile.log\n");
        create_log(code, tokens);
        free_tables(rd.names);
        STACK_DTOR(&rd.visibilities, SUCCESSFUL_RETURN);
        free_tokens(tokens, strlen(code) + 1);
        free(code);
        return -1;

    }
    print_html(root, *rd.names, FNAME, PIC_NAME);

    FILE *fp = fopen("txt_files/tree.txt", "w");
    print_tree(fp, root, names);
    fclose(fp);

    tree_dtor(root);
    STACK_DTOR(&rd.visibilities, SUCCESSFUL_RETURN);

    free_tables(rd.names);
    free_tokens(tokens, strlen(code) + 1);
    free(code);

    return 0;
}