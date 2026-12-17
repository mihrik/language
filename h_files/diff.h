#ifndef DIFF_H
#define DIFF_H

#include "special_types.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "colors.h"
#include <assert.h>
#include <math.h>

const int MAX_EQUATION_LEN = 20000;
const double EPSILON = 1e-5;

double eval_equation(node_t *root, double x_meaning);
node_t * diff(const node_t *node, variable var);
node_t * find_derivative(node_t *node, bool *error, variable var);
void delete_neutrals(node_t **node, int *changes, bool *error);
bool is_zero(double num);
double calculations (node_t *root, double x_meaning);
void simplify_add(node_t **node, int *changes);
void simplify_mul(node_t **node, int *changes);
void simplify_div(node_t **node, int* changes);
void simplify_exp(node_t **node, int *changes);
void simplify_sub(node_t **node, int *changes);
void simplify_log(node_t **node, int *changes);
void delete_similar(node_t **node, int *changes, bool *error);
bool equal_vars(node_t *node1, node_t *node2);
void simplify_operation(node_t **node, int *changes, bool *error);
void similar_ops(node_t **node, int *changes, bool *error);
void check_div(node_t **node, bool *error);
void check_log(node_t **node, bool *error);
void check_exp(node_t **node, bool *error);
void simplifier(node_t **root, bool *error);
node_t * diff_add(const node_t *node, variable var);
node_t * diff_sub(const node_t *node, variable var);
node_t * diff_mul(const node_t *node, variable var);
node_t * diff_div(const node_t *node, variable var);
node_t * diff_log(const node_t *node, variable var);
node_t * diff_exp(const node_t *node, variable var);
node_t * diff_sin(const node_t *node, variable var);
node_t * diff_cos(const node_t *node, variable var);
node_t * diff_tan(const node_t *node, variable var);
node_t * diff_cot(const node_t *node, variable var);
node_t * diff_arcsin(const node_t *node, variable var);
node_t * diff_arccos(const node_t *node, variable var);
node_t * diff_arctan(const node_t *node, variable var);
node_t * diff_arccot(const node_t *node, variable var);
node_t * diff_sh(const node_t *node, variable var);
node_t * diff_ch(const node_t *node, variable var);
node_t * diff_th(const node_t *node, variable var);
node_t * diff_cth(const node_t *node, variable var);
node_t * differentiate_op(const node_t *node, variable var);
int get_node_leafs(const node_t *node);

#endif