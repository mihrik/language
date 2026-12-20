#ifndef TREE_H
#define TREE_H

#include "special_types.h"
#include <stdio.h>

arithmetic_op get_complex_op(const char user_input[]);
bool is_op(const token_t *tokens, int idx, arithmetic_op op);
node_t * node_ctor(double value, type_t type, node_t *left_child, node_t *right_child);
int node_dtor(node_t **node);
int tree_dtor(node_t *root);
node_t *copy_node(const node_t *node, node_t *parent);
void set_parent(node_t *root);
bool is_num(node_t *node);
bool is_op(node_t *node);
bool is_unary(node_t *node);
bool node_is_number(node_t *node, double num);
node_t * get_tree(recursive_descend_t *rd);
node_t * get_unary(recursive_descend_t *rd);
node_t * get_add_sub(recursive_descend_t *rd);
node_t * get_mul_div(recursive_descend_t *rd);
node_t * get_fractions(recursive_descend_t *rd);
node_t * get_exp(recursive_descend_t *rd);
node_t * get_log(recursive_descend_t *rd);
node_t * get_variable_rd(recursive_descend_t *rd, get_var_mode mode);
node_t * get_num(recursive_descend_t *rd);
node_t * syntax_error(recursive_descend_t *rd);
node_t * get_assignment(recursive_descend_t *rd);
int find_name(name_table_t name_table, const char *name);
node_t * get_special_operation(recursive_descend_t *rd);
node_t * get_if(recursive_descend_t *rd);
node_t * get_statement(recursive_descend_t *rd);
node_t * get_while(recursive_descend_t *rd);
void create_log(const char code[], token_t *tokens);
int find_bad_token(token_t *tokens, size_t len);
void free_table(name_table_t *table);
void free_tables(name_table_t *names[]);
node_t * get_print(recursive_descend_t *rd);
node_t * get_for(recursive_descend_t *rd);
node_t * get_def(recursive_descend_t *rd);
node_t *get_params(recursive_descend_t *rd, get_params_mode mode);
node_t * get_call(recursive_descend_t *rd);
int find_or_add_name(recursive_descend_t *rd, const char *name, get_var_mode mode);
node_t * get_init(recursive_descend_t *rd);
error_codes enter_visibility(recursive_descend_t *rd, table_type type);
error_codes quit_visibility(recursive_descend_t *rd);


#endif