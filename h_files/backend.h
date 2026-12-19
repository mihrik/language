#include "../h_files/diff.h"
#include "../h_files/dsl.h"
#include "../h_files/tree.h"
#include "../h_files/vm.h"
#include "../h_files/stack.h"

const int start_BX = 101;

void translate(FILE *fp, node_t *node, int *frame_size, int *id_equivalent);
void translate_if(FILE *fp, node_t *node, int *cycle_cnt, int *frame_size, int *id_equivalent);
void translate_while(FILE *fp, node_t *node, int *cycle_cnt, int *frame_size, int *id_equivalent);
void translate_call(FILE *fp, node_t *node, int *frame_size, int *id_equivalent);
void translate_def(FILE *fp, node_t *node, int *frame_size);
void translate_ret(FILE *fp, node_t *node, int *frame_size, int *id_equivalent);
void translate_assignment(FILE *fp, node_t *node, int *frame_size, int *id_equivalent);
void translate_operation(FILE *fp, node_t *node, int *cycle_cnt, int *frame_size, int *id_equivalent);
void renew_stack_frame(FILE *fp, int *frame_size);
int eval_args(node_t *params);