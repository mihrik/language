#ifndef TOKENIZATOR_H
#define TOKENIZATOR_H

#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "special_types.h"
#include <ctype.h>

long get_file_size(const char *name);
char * read_code(const char *name);
void skip_spaces(const char *code, size_t *idx);
token_t * get_tokens(const char *code, bool *has_error);
bool allowed_symbol_after_digit(const char *code, int idx);
int tokens_get_num(const char code[], size_t *idx, token_t *tokens, int *tokens_idx);
int get_figure_bracket(const char code[], size_t *idx, token_t *tokens, int *tokens_idx) ;
int get_bracket(const char code[], size_t *idx, token_t *tokens, int *tokens_idx);
int get_arsign(const char code[], size_t *idx, token_t *tokens, int *tokens_idx);
int get_string(const char code[], size_t *idx, token_t *tokens, int *tokens_idx);
void free_tokens(token_t *tokens, size_t size);
token_t * text_analysis(const char *code, bool *has_error, token_t *tokens, size_t code_len);
bool is_common_bracket(int elem);
bool is_figure_bracket(int elem);
bool is_digit(int elem);
void skip_comments(const char *code, size_t *idx);
token_t * second_pass(token_t *tokens, const char code[], size_t len);
bool get_complex_token(const char code[], node_t *node, token_t *tokens, token_t *final_tokens, size_t *i, size_t *j, size_t len);
bool get_unary_minus(node_t *node, token_t *tokens, token_t *final_tokens, size_t *i, size_t *j, size_t len);
bool match_three_words(const char code[], token_t *tokens, token_t *final_tokens, size_t *i, size_t *j, size_t len, const char *first_word, const char *second_word, const char *third_word, arithmetic_op op);
bool match_two_words(const char code[], token_t *tokens, token_t *final_tokens, size_t *i, size_t *j, size_t len, const char *first_word, const char *second_word, arithmetic_op op);



#endif