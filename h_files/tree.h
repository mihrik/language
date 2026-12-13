#ifndef TREE_H
#define TREE_H

#include "special_types.h"
#include <stdio.h>

arithmetic_op get_complex_op(const char user_input[]);
node_t * node_ctor(double value, type_t type, node_t *left_child, node_t *right_child);
int node_dtor(node_t **node);
int tree_dtor(node_t *root);
node_t *copy_node(const node_t *node, node_t *parent);
void set_parent(node_t *root);
bool is_num(node_t *node);
bool is_op(node_t *node);
bool is_unary(node_t *node);
bool node_is_number(node_t *node, double num);
node_t * get_tree(const char *str);
node_t * get_unary(const char *str, int *idx);
node_t * get_add_sub(const char *str, int *idx);
node_t * get_mul_div(const char *str, int *idx);
node_t * get_fractions(const char *str, int *idx);
node_t * get_exp(const char *str, int *idx);
node_t * get_log(const char *str, int *idx);
node_t * get_special_operation(const char *str, int *idx);
node_t * get_variable_rd(const char *str, int *idx);
node_t * get_num(const char *str, int *idx);
[[noreturn]] void syntax_error(const char *str, int idx);
node_t * get_assignment(const char *str, int *idx);


#endif