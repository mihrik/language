#ifndef NAME_TABLE_H
#define NAME_TABLE_H

#include <stdio.h>

typedef enum table_type
{
    IF_TYPE   = 1,
    FUNC_TYPE = 2,
    GLOBAL    = 3,
    FUNC      = 4
} table_type;

typedef struct name_table_t
{
    char **names;
    size_t size;
    size_t capacity;
    table_type type;
} name_table_t;

#endif