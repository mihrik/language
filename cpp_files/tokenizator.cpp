#include "../h_files/tokenizator.h"
#include "../h_files/dsl.h"
#include "../h_files/tree.h"


char * read_code(const char *name)
{
    assert(name);

    int file_num = open(name, O_RDONLY);
    if (file_num == -1)
        return NULL;

    long buf_size = get_file_size(name);
    char *buffer = (char *)calloc((size_t)buf_size + 1, sizeof(char));
    if (buffer == NULL)
        return NULL;

    read(file_num, buffer, (size_t)buf_size);
    buffer[buf_size] = '\0';

    if (close(file_num) == -1)
        return NULL;
    return buffer;
}

long get_file_size(const char *name)
{
    assert(name);

    struct stat file_info = {};
    stat(name, &file_info);

    return file_info.st_size;
}

void skip_spaces(const char *code, size_t *idx)
{
    while (isspace(code[*idx]))
    {
        (*idx)++;
    }
}

#define SKIP_ skip_spaces(code, &idx)

bool allowed_symbol_after_digit(const char *code, int idx)
{
    int symbol = code[idx];

    bool arsign = (symbol == '+' || symbol == '-' || symbol == '/'
        || symbol == '*' || symbol == '^');

    bool fraction = (symbol == ')' || symbol == '}');

    bool space = (isspace(symbol));

    bool finish_symbol = (symbol == ';');

    return finish_symbol || space || fraction || arsign;
}
// TODO
int tokens_get_num(const char code[], size_t *idx, token_t *tokens, int *tokens_idx) // TODO error_codes
{
    int ofs = -1;
    double num = 0;
    sscanf(code + *idx, "%lg%n", &num, &ofs);
    tokens[*tokens_idx].node = _NUM(num);
    tokens[*tokens_idx].start_idx = *idx;
    (*idx) += (size_t)ofs;
    tokens[*tokens_idx].end_idx = *idx;
    (*tokens_idx)++;
    if (!allowed_symbol_after_digit(code, (int)*idx))
        return 0;

    return 1;
}

int get_figure_bracket(const char code[], size_t *idx, token_t *tokens, int *tokens_idx) // TODO error_codes
{
    if (code[*idx] == '}')
    {
        tokens[*tokens_idx].node = _FIGCBR;
    }
    else
        tokens[*tokens_idx].node = _FIGOBR;

    tokens[*tokens_idx].start_idx = *idx;
    (*idx)++;
    tokens[*tokens_idx].end_idx = *idx;
    (*tokens_idx)++;

    return 1;
}

int get_bracket(const char code[], size_t *idx, token_t *tokens, int *tokens_idx) // TODO error_codes
{
    if (code[*idx] == ')')
    {
        tokens[*tokens_idx].node = _CBR;
    }
    else
        tokens[*tokens_idx].node = _OBR;

    tokens[*tokens_idx].start_idx = *idx;
    (*idx)++;
    tokens[*tokens_idx].end_idx = *idx;
    (*tokens_idx)++;

    return 1;
}

int get_arsign(const char code[], size_t *idx, token_t *tokens, int *tokens_idx) // TODO error_codes
{
    tokens[*tokens_idx].start_idx = *idx;
    switch (code[*idx])
    {
        case '+': tokens[*tokens_idx].node = _ADD(NULL, NULL); break;
        case '-': tokens[*tokens_idx].node = _SUB(NULL, NULL); break;
        case '*': tokens[*tokens_idx].node = _MUL(NULL, NULL); break;
        case '/': tokens[*tokens_idx].node = _DIV(NULL, NULL); break;
        case '^': tokens[*tokens_idx].node = _EXP(NULL, NULL); break;
        case '=': tokens[*tokens_idx].node = _EQ(NULL, NULL) ; break;
    }
    (*idx)++;
    tokens[*tokens_idx].end_idx = *idx;
    (*tokens_idx)++;

    return 1;
}

int get_end(size_t *idx, token_t *tokens, int *tokens_idx) // TODO error_codes
{
    tokens[*tokens_idx].node = _END;
    tokens[*tokens_idx].start_idx = *idx;
    (*idx)++;
    tokens[*tokens_idx].end_idx = *idx;
    (*tokens_idx)++;

    return 1;
}

int get_string(const char code[], size_t *idx, token_t *tokens, int *tokens_idx)
{
            char *buffer = NULL;
            int ofs = -1;
            sscanf(code + *idx, "%m[A-Za-z_]%n", &buffer, &ofs);
            if (ofs == -1)
            {
                return 0;
            }
            tokens[*tokens_idx].start_idx = *idx;
            arithmetic_op op = get_complex_op(buffer);
            *idx += (size_t)ofs;
            tokens[*tokens_idx].end_idx = *idx;
            free(buffer);
            if (op == UKS)
            {
                tokens[*tokens_idx].node = node_ctor(0, VAR, NULL, NULL);
            }
            else
            {
                tokens[*tokens_idx].node = node_ctor(op, OP, NULL, NULL);
            }
            (*tokens_idx)++;

            return 1;
}
//  TODO errors
token_t * get_tokens(const char *code, bool *has_error)
{
    size_t idx = 0;
    int tokens_idx = 0;
    size_t code_len = strlen(code);
    token_t *tokens = (token_t *) calloc(code_len + 1, sizeof(token_t));
    if (tokens == NULL)
        return NULL;

    SKIP_;
    while (code[idx] != '\0')
    {
        if (idx >= code_len)
            return NULL;

        if ('0' <= code[idx] && code[idx] <= '9')
        {
            if (tokens_get_num(code, &idx, tokens, &tokens_idx) == 0)
            {
                tokens[tokens_idx].start_idx = idx;
                tokens[tokens_idx].end_idx = idx + 1;
                tokens[tokens_idx].has_error = true;
                *has_error = true;
                return tokens;
            }
        }
        else if (code[idx] == ')' || code[idx] == '(')
        {
            get_bracket(code, &idx, tokens, &tokens_idx);
        }
        else if (code[idx] == '}' || code[idx] == '{')
        {
            get_figure_bracket(code, &idx, tokens, &tokens_idx);
        }
        else if (code[idx] == '+' || code[idx] == '-'
            || code[idx] == '/' || code[idx] == '*'
            || code[idx] == '^' || code[idx] == '=')
        {
            get_arsign(code, &idx, tokens, &tokens_idx);
        }
        else if (code[idx] == ';')
        {
            get_end(&idx, tokens, &tokens_idx);
        }
        else
        {
            if (get_string(code, &idx, tokens, &tokens_idx) != 1)
            {
                tokens[tokens_idx].has_error = true;
                tokens[tokens_idx].start_idx = idx;
                tokens[tokens_idx].end_idx = idx + 1;
                *has_error = true;
                return tokens;
            }
        }
        SKIP_;
    }

    return tokens;
}

void free_tokens(token_t *tokens, size_t size)
{
    if (tokens == NULL)
        return;
    for (size_t i = 0; i < size; i++)
    {
        if (tokens[i].node != NULL)
            tree_dtor(tokens[i].node);
    }

    free(tokens);
}

#undef SKIP_