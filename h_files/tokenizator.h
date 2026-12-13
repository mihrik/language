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
token_t * get_tokens(const char *code);
bool allowed_symbol_after_digit(const char *code, int idx);
int tokens_get_num(const char code[], size_t *idx, token_t *tokens, int *tokens_idx);
int get_figure_bracket(const char code[], size_t *idx, token_t *tokens, int *tokens_idx) ;
int get_bracket(const char code[], size_t *idx, token_t *tokens, int *tokens_idx);
int get_bracket(const char code[], size_t *idx, token_t *tokens, int *tokens_idx);
int get_end(const char code[], size_t *idx, token_t *tokens, int *tokens_idx);
int get_string(const char code[], size_t *idx, token_t *tokens, int *tokens_idx);
void free_tokens(token_t *tokens, size_t size);

#endif