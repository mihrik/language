#ifndef DUMP_H
#define DUMP_H
#include "diff.h"

const char * const PIC_NAME = "MEOW";
const char * const FNAME = "LOGFILE.html";
const char * const LATEX_NAME = "latex.tex";
const int MAX_FILE_NAME_LEN = 40;
const int MAX_COMMAND_NAME_LEN = 120;
const int MAX_OUTPUT_LEN = 500;
const int ENG_ALPHABET_POWER = 26;
const int SUBSTITUTION_REASON = 8;

int prepare_png(node_t *root, name_table_t name_table[MAX_NAME_TABLES_QUANTITY], const char fname[]);
int print_html(node_t *root, name_table_t name_table[MAX_NAME_TABLES_QUANTITY], const char fname[], const char pic_name[]);
int print_spears(node_t *root, name_table_t name_table[MAX_NAME_TABLES_QUANTITY], FILE *png);
void dump_num(FILE *png, node_t *root);
void dump_var(FILE *png, node_t *root, name_table_t name_table[MAX_NAME_TABLES_QUANTITY]);
void dump_op(FILE *png, node_t *root);
void dump_val(FILE *png, name_table_t name_table[MAX_NAME_TABLES_QUANTITY], node_t *root);
void tex_dump_type(FILE *tex, node_t **root);
void sub_latex_dump(FILE *tex, node_t **root);
void add_latex_dump(FILE *tex, node_t **root);
void mul_latex_dump(FILE *tex, node_t **root);
void div_latex_dump(FILE *tex, node_t **root);
void op_latex_dump(FILE *tex, node_t **root);
void var_latex_dump(FILE *tex, node_t **root);
void exp_latex_dump(FILE *tex, node_t **root);
void log_latex_dump(FILE *tex, node_t **root);
void cot_latex_dump(FILE *tex, node_t **root);
void tan_latex_dump(FILE *tex, node_t **root);
void cos_latex_dump(FILE *tex, node_t **root);
void sin_latex_dump(FILE *tex, node_t **root);
void arccot_latex_dump(FILE *tex, node_t **root);
void arctan_latex_dump(FILE *tex, node_t **root);
void arccos_latex_dump(FILE *tex, node_t **root);
void arcsin_latex_dump(FILE *tex, node_t **root);
void ch_latex_dump(FILE *tex, node_t **root);
void th_latex_dump(FILE *tex, node_t **root);
void cth_latex_dump(FILE *tex, node_t **root);
void sh_latex_dump(FILE *tex, node_t **root);
int find_free_sub(void);
void latex_dump_substitutions(FILE *tex);
void sst_latex_dump(FILE *tex, node_t **root);
void do_substitutions(node_t **root, bool allow);
void tex_dump_sub(FILE *tex, node_t *root);
void clear_substitutions(void);
void print_tree(FILE *fp, const node_t *root, name_table_t *name_table[MAX_NAME_TABLES_QUANTITY]);

#endif