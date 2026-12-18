#include "../h_files/diff.h"
#include "../h_files/dsl.h"
#include "../h_files/tree.h"
#include "../h_files/vm.h"

void translate(FILE *fp, node_t *node);
void translate_if(FILE *fp, node_t *node, int *cycle_cnt);
void translate_while(FILE *fp, node_t *node, int *cycle_cnt);
void translate_call(FILE *fp, node_t *node);
void translate_def(FILE *fp, node_t *node);
void translate_ret(FILE *fp, node_t *node);
void translate_assignment(FILE *fp, node_t *node);
void translate_operation(FILE *fp, node_t *node, int *cycle_cnt);