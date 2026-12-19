#ifndef MIDDLEEND_H
#define MIDDLEEND_H

#include "../h_files/special_types.h"
#include "../h_files/dsl.h"
#include "../h_files/tree.h"
#include "../h_files/stack.h"

error_codes read_equation_me(FILE *fp, node_t **out, node_t *prev_node, name_table_t *names);
bool is_arsign_me(int sign);
arithmetic_op get_op_me(int op);
error_codes number_analysis_me(char user_input[], node_t *node);
error_codes operation_analysis_me(char user_input[], node_t *node);
error_codes value_analysis_me(char user_input[], node_t *node, name_table_t *names);
bool is_unary_me(node_t *node);
bool is_num_me(node_t *node);
bool is_op_me(node_t *node);
bool node_is_number_me(node_t *node, double num);
error_codes variable_analysis_me(const char *name, node_t *node, name_table_t *names);
error_codes read_child_me(FILE *fp, node_t **child, node_t *parent, name_table_t *names);
int find_or_add_name_me(name_table_t *table, const char *name, get_var_mode mode);
arithmetic_op get_complex_op_me(const char user_input[]);



#endif