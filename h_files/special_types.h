#ifndef SPECIAL_TYPES_H
#define SPECIAL_TYPES_H

#include <stdio.h>
#include "stack.h"

const int MAX_NAMES_QUANTITY = 30;

typedef enum arithmetic_op
{
    ADD    = 1,
    SUB    = 2,
    MUL    = 3,
    DIV    = 4,
    EXP    = 5,
    LOG    = 6,
    COS    = 7,
    SIN    = 8,
    TAN    = 9,
    COT    = 10,
    ARCSIN = 11,
    ARCCOS = 12,
    ARCTAN = 13,
    ARCCOT = 14,
    TH     = 15,
    CTH    = 16,
    SH     = 17,
    CH     = 18,
    LN     = 19,
    OPRTN  = 20,
    ASSGN  = 21,
    OBR    = 22,
    CBR    = 23,
    END    = 24,
    FIGCBR = 25,
    FIGOBR = 26,
    IF     = 27,
    WHILE  = 28,
    FOR    = 29,
    UKS = 666
} arithmetic_op;

typedef enum variable
{
    VAR_X = 1,
    VAR_Y = 2,
    VAR_Z = 3,
    UKV   = 4
} variable;

typedef enum type_t
{
    NUM = 1,
    VAR = 2,
    OP  = 3,
    SST = 4
} type_t;

typedef union val_type
{
    double number;
    arithmetic_op op;
    variable var;
    int sub;
} val_type;

typedef struct node_t
{
    type_t type;
    val_type value;
    node_t *left_child;
    node_t *right_child;
    node_t *parent;
} node_t;

typedef struct token_t
{
    node_t *node;
    size_t start_idx;
    size_t end_idx;
    bool has_error;
} token_t;

typedef enum table_type
{
    IF_TYPE   = 1,
    FUNC_TYPE = 2,
    GLOBAL    = 3
} table_type;

typedef struct name_table_t
{
    char **names;
    size_t size;
    size_t capacity;
    table_type type;
} name_table_t;

// TODO stack

typedef struct recursive_descend_t
{
    token_t *tokens;
    const char *code;
    int idx;
    name_table_t *names;
    bool has_error;
} recursive_descend_t;

#endif