#ifndef SPECIAL_TYPES_H
#define SPECIAL_TYPES_H

#include <stdio.h>
#include "stack.h"
#include "name_table.h"

const int MAX_NAME_TABLES_QUANTITY = 100;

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
    DEF    = 30,
    CALL   = 31,
    RET    = 32,
    PARAM  = 33,
    INIT   = 34,
    SQRT   = 35,
    PRINT  = 36,
    GO     = 37,
    TO     = 38,
    BOARD  = 39,
    HALVA  = 40,
    NOT    = 41,
    WILL   = 42,
    BYE    = 43,
    STEP   = 44,
    UNCTRL = 45,
    MONSTR = 46,
    NOW    = 47,
    COCK   = 48,
    SIGN   = 49,
    PSG    = 50,
    VV     = 51,
    KOPEIKU= 52,
    IZ     = 53,
    KOPEIKI= 54,
    TAKE   = 55,
    KOREN  = 56,
    UKS = 666
} arithmetic_op;

typedef enum get_params_mode
{
    CALL_M = 1,
    DEF_M  = 2
} get_params_mode;

typedef enum get_var_mode
{
    CHNG = 1,
    STRT = 2,
    ANY  = 3
} get_var_mode;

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
    int var;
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

typedef struct recursive_descend_t
{
    token_t *tokens;
    const char *code;
    int idx;
    int cur_table;
    name_table_t *names[MAX_NAME_TABLES_QUANTITY];
    stack_t visibilities;
    bool has_error;
} recursive_descend_t;

#endif