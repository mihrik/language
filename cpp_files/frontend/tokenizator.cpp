#include "../../h_files/tokenizator.h"
#include "../../h_files/dsl.h"
#include "../../h_files/tree.h"
#include "../../h_files/middleend.h"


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

    bool comment = (symbol == '<');

    return space || fraction || arsign || comment;
}

int tokens_get_num(const char code[], size_t *idx, token_t *tokens, int *tokens_idx)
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

int get_figure_bracket(const char code[], size_t *idx, token_t *tokens, int *tokens_idx)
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

int get_bracket(const char code[], size_t *idx, token_t *tokens, int *tokens_idx)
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

int get_arsign(const char code[], size_t *idx, token_t *tokens, int *tokens_idx)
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
// TODO 2 прохода и избавиться от '_'
int get_string(const char code[], size_t *idx, token_t *tokens, int *tokens_idx)
{
    char *buffer = NULL;
    int ofs = -1;
    sscanf(code + *idx, "%m[^ \t\n(){}=+*/^;<-]%n", &buffer, &ofs);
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

#define HANDLE_ERROR_ {\
    tokens[tokens_idx].has_error = true;\
    tokens[tokens_idx].start_idx = idx;\
    tokens[tokens_idx].end_idx = idx + 1;\
    *has_error = true;\
    return tokens;\
}

bool is_common_bracket(int elem)
{
    return elem == ')' || elem == '(';
}

bool is_figure_bracket(int elem)
{
    return elem == '}' || elem == '{';
}

bool is_digit(int elem)
{
    return  '0' <= elem && elem <= '9';
}

void skip_comments(const char *code, size_t *idx)
{
    while (code[*idx] != '>' && code[*idx] != '\0')
    {
        (*idx)++;
    }

    if (code[*idx] == '>')
        (*idx)++;

    if (code[*idx] == '\0')
    {
        PRINT_COLOR(EXTRA_RED_, "Wrong comments format\n");
        return;
    }
}

token_t * text_analysis(const char *code, bool *has_error, token_t *tokens, size_t code_len)
{
    size_t idx = 0;
    int tokens_idx = 0;

    SKIP_;
    while (code[idx] != '\0')
    {
        if (idx >= code_len)
            return NULL;

        if (is_digit(code[idx]))
        {
            if (tokens_get_num(code, &idx, tokens, &tokens_idx) == 0)
                HANDLE_ERROR_
        }
        else if (is_common_bracket(code[idx]))
        {
            get_bracket(code, &idx, tokens, &tokens_idx);
        }
        else if (is_arsign_me(code[idx]))
        {
            get_arsign(code, &idx, tokens, &tokens_idx);
        }
        else if (code[idx] == '<')
        {
            skip_comments(code, &idx);
        }
        else
        {
            if (get_string(code, &idx, tokens, &tokens_idx) != 1)
                HANDLE_ERROR_
        }
        SKIP_;
    }

    return tokens;
}

token_t * get_tokens(const char *code, bool *has_error)
{
    size_t code_len = strlen(code);
    token_t *tokens = (token_t *) calloc(code_len + 1, sizeof(token_t));
    if (tokens == NULL)
        return NULL;

    return text_analysis(code, has_error, tokens, code_len);
}

#undef HANDLE_ERROR_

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

token_t * second_pass(token_t *tokens, size_t len)
{
    token_t * final_tokens = (token_t *) calloc(len + 1, sizeof(token_t));
    if (final_tokens == NULL)
        return NULL;

    for (size_t i = 0, j = 0; j <= len && i <= len; i++, j++)
    {
        if (tokens[j].node != NULL)
        {
            node_t *node = tokens[j].node;
            if (get_unary_minus(node, tokens, final_tokens, &i, &j, len) == true)
                continue;
            if (get_complex_token(node, tokens, final_tokens, &i, &j, len) == true)
                continue;
            final_tokens[i].node = _COPY(node);
            final_tokens[i].start_idx = tokens[j].start_idx;
            final_tokens[i].end_idx = tokens[j].end_idx;
        }
    }

    free_tokens(tokens, len + 1);
    return final_tokens;
}

bool get_unary_minus(node_t *node, token_t *tokens, token_t *final_tokens, size_t *i, size_t *j, size_t len)
{
    if (is_op(node) && node->value.op == SUB)
    {
        if (*j > 0)
        {
            node_t *prev_node = tokens[*j-1].node;
            if (is_op(prev_node) && (prev_node->value.op == ASSGN || prev_node->value.op == OBR))
            {
                if (*j < len)
                {
                    node_t *next_node = tokens[*j+1].node;
                    if (is_num(next_node))
                    {
                        final_tokens[*i].node = _NUM(-next_node->value.number);
                        final_tokens[*i].start_idx = tokens[*j].start_idx;
                        final_tokens[*i].end_idx   = tokens[*j+1].end_idx;
                        (*j)++;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

#define MATCH_THREE(first_word, second_word, third_word, op) match_three_words(tokens, final_tokens, i, j, len, (first_word), (second_word), (third_word), (op))
#define MATCH_TWO(first_word, second_word, op) match_two_words(tokens, final_tokens, i, j, len, (first_word), (second_word), (op))
// TODO structs match
bool get_complex_token(node_t *node, token_t *tokens, token_t *final_tokens, size_t *i, size_t *j, size_t len)
{
    if (node->type == VAR)
    {
        if (MATCH_THREE(GO, TO, BOARD, IF) == true)
            return true;
        if (MATCH_THREE(HALVA, NOT, WILL, CALL) == true)
            return true;
        if (MATCH_TWO(BYE, STEP, WHILE) == true)
            return true;
        if (MATCH_TWO(UNCTRL, MONSTR, FOR) == true)
            return true;
        if (MATCH_TWO(NOW, COCK, DEF) == true)
            return true;
        if (MATCH_TWO(SIGN, PSG, RET) == true)
            return true;
        if (MATCH_TWO(VV, KOPEIKU, FIGOBR) == true)
            return true;
        if (MATCH_TWO(IZ, KOPEIKI, FIGCBR) == true)
            return true;
        if (MATCH_TWO(TAKE, KOREN, SQRT) == true)
            return true;
    } // TODO для каждого слова токен с номером, скеиваем последовательности чисел, КОНСТАНТЫ, снова ТАБЛЦИЦА ЗАМЕН, есть таблица - можем пройти в цикле

    return false;
}

bool match_three_words(token_t *tokens, token_t *final_tokens, size_t *i, size_t *j, size_t len, arithmetic_op first_op, arithmetic_op second_op, arithmetic_op third_op, arithmetic_op op)
{
    if (is_op(tokens, (int)*j, first_op))
    {
        if (*j < len && tokens[*j+1].node != NULL)
        {
            if (is_op(tokens, (int)(*j + 1), second_op))
            {
                if (*j < len - 1 && tokens[*j+2].node != NULL)
                {
                    if (is_op(tokens, (int)(*j + 2), third_op))
                    {
                        final_tokens[*i].node = node_ctor(op, OP, NULL, NULL);
                        final_tokens[*i].start_idx = tokens[*j].start_idx;
                        final_tokens[*i].end_idx   = tokens[*j+2].end_idx;
                        (*j) += 2;
                        return true;
                    }
                }
            }
        }
    }

    return false;
}

bool match_two_words(token_t *tokens, token_t *final_tokens, size_t *i, size_t *j, size_t len, arithmetic_op first_op, arithmetic_op second_op, arithmetic_op op)
{
    if (is_op(tokens, (int)*j, first_op))
    {
        if (*j < len && tokens[*j+1].node != NULL)
        {
            if (is_op(tokens, (int)(*j+1), second_op))
            {
                final_tokens[*i].node = node_ctor(op, OP, NULL, NULL);
                final_tokens[*i].start_idx = tokens[*j].start_idx;
                final_tokens[*i].end_idx   = tokens[*j+1].end_idx;
                (*j) += 1;
                return true;
            }
        }
    }

    return false;
}

#undef SKIP_