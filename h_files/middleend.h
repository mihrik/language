#ifndef MIDDLEEND_H
#define MIDDLEEND_H

#include "../h_files/special_types.h"
#include "../h_files/dsl.h"
#include "../h_files/tree.h"
#include "../h_files/stack.h"

error_codes read_equation_me(FILE *fp, node_t *node, node_t *prev_node);
bool is_arsign_me(int sign);
arithmetic_op get_op_me(int op);
error_codes number_analysis_me(char user_input[], node_t *node);
error_codes operation_analysis_me(char user_input[], node_t *node);
error_codes value_analysis_me(char user_input[], node_t *node);
bool is_unary_me(node_t *node);
error_codes nodes_checking_me(node_t *node, FILE *fp);
bool is_num_me(node_t *node);
bool is_op_me(node_t *node);
bool node_is_number_me(node_t *node, double num);
error_codes variable_analysis_me(node_t *node);


#endif