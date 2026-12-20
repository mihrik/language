#include "../h_files/dump.h"
#include "../h_files/colors.h"
#include "../h_files/tree.h"
#include "../h_files/dsl.h"
#include "../h_files/diff.h"
#include "../h_files/middleend.h"

static const int MAX_OPERATION_NAME_LEN = 10;

typedef struct operation
{
    const char name[MAX_OPERATION_NAME_LEN];
    arithmetic_op op;
    void (*latex_f)(FILE *tex, node_t **root);
    bool met_in_equation;
} operation;

static operation operations[] =
{
    {.name = "+"     , .op = ADD   , .latex_f = add_latex_dump   , .met_in_equation = false},
    {.name = "-"     , .op = SUB   , .latex_f = sub_latex_dump   , .met_in_equation = false},
    {.name = "*"     , .op = MUL   , .latex_f = mul_latex_dump   , .met_in_equation = false},
    {.name = "/"     , .op = DIV   , .latex_f = div_latex_dump   , .met_in_equation = false},
    {.name = "^"     , .op = EXP   , .latex_f = exp_latex_dump   , .met_in_equation = false},
    {.name = "log"   , .op = LOG   , .latex_f = log_latex_dump   , .met_in_equation = false},
    {.name = "cos"   , .op = COS   , .latex_f = cos_latex_dump   , .met_in_equation = false},
    {.name = "sin"   , .op = SIN   , .latex_f = sin_latex_dump   , .met_in_equation = false},
    {.name = "tan"   , .op = TAN   , .latex_f = tan_latex_dump   , .met_in_equation = false},
    {.name = "cot"   , .op = COT   , .latex_f = cot_latex_dump   , .met_in_equation = false},
    {.name = "arcsin", .op = ARCSIN, .latex_f = arcsin_latex_dump, .met_in_equation = false},
    {.name = "arccos", .op = ARCCOS, .latex_f = arccos_latex_dump, .met_in_equation = false},
    {.name = "arctan", .op = ARCTAN, .latex_f = arctan_latex_dump, .met_in_equation = false},
    {.name = "arccot", .op = ARCCOT, .latex_f = arccot_latex_dump, .met_in_equation = false},
    {.name = "th"    , .op = TH    , .latex_f = th_latex_dump    , .met_in_equation = false},
    {.name = "cth"   , .op = CTH   , .latex_f = cth_latex_dump   , .met_in_equation = false},
    {.name = "sh"    , .op = SH    , .latex_f = sh_latex_dump    , .met_in_equation = false},
    {.name = "ch"    , .op = CH    , .latex_f = ch_latex_dump    , .met_in_equation = false},
    {.name = "ln"    , .op = LN    , .latex_f = ch_latex_dump    , .met_in_equation = false},
    {.name = "op"    , .op = OPRTN , .latex_f = NULL             , .met_in_equation = false},
    {.name = "="     , .op = ASSGN , .latex_f = NULL             , .met_in_equation = false},
    {.name = "OBR!"  , .op = OBR   , .latex_f = NULL             , .met_in_equation = false},
    {.name = "CBR!"  , .op = CBR   , .latex_f = NULL             , .met_in_equation = false},
    {.name = "END!"  , .op = END   , .latex_f = NULL             , .met_in_equation = false},
    {.name = "FIGCBR", .op = FIGCBR, .latex_f = NULL             , .met_in_equation = false},
    {.name = "FIGOBR", .op = FIGOBR, .latex_f = NULL             , .met_in_equation = false},
    {.name = "if"    , .op = IF    , .latex_f = NULL             , .met_in_equation = false},
    {.name = "while" , .op = WHILE , .latex_f = NULL             , .met_in_equation = false},
    {.name = "for"   , .op = FOR   , .latex_f = NULL             , .met_in_equation = false},
    {.name = "def"   , .op = DEF   , .latex_f = NULL             , .met_in_equation = false},
    {.name = "call"  , .op = CALL  , .latex_f = NULL             , .met_in_equation = false},
    {.name = "return", .op = RET   , .latex_f = NULL             , .met_in_equation = false},
    {.name = "param" , .op = PARAM , .latex_f = NULL             , .met_in_equation = false},
    {.name = "init"  , .op = INIT  , .latex_f = NULL             , .met_in_equation = false},
    {.name = "sqrt"  , .op = SQRT  , .latex_f = NULL             , .met_in_equation = false},
    {.name = "print" , .op = PRINT , .latex_f = NULL             , .met_in_equation = false}
};

static node_t * substitutions[ENG_ALPHABET_POWER] = {};

static int pic_num = 0;
static int node_num = 0;

int print_spears(node_t *root, name_table_t name_table[MAX_NAME_TABLES_QUANTITY], FILE *png)
{
    node_num++;

    if (node_num != 0)
    {
        fprintf(png, "node%d [color=\"BLACK\", penwidth=1];\n", node_num);
    }

    int cur_node = node_num;

    dump_val(png, name_table, root);

    if (root->left_child)
    {
        fprintf(png, "node%d -> ", cur_node);
        print_spears(root->left_child, name_table, png);
    }
    if (!is_unary(root))
    {
        if (root->right_child)
        {
            fprintf(png, "node%d -> ", cur_node);
            print_spears(root->right_child, name_table, png);
        }
    }

    return 1;
}

int prepare_png(node_t *root, name_table_t name_table[MAX_NAME_TABLES_QUANTITY], const char fname[])
{

    FILE *png = fopen(fname, "w+");

    if (png == NULL)
    {
        PRINT_COLOR(EXTRA_RED_, "UNAVAILABLE FILE: <%s>, while doing prepare_png\n", fname);
        return 0;
    }

    fprintf(png, "digraph {\n\n");
    fprintf(png, "splines=line;\n");

    node_num = 0;
    print_spears(root, name_table, png);

    fprintf(png, "}\n");

    fclose(png);

    return 1;
}

int print_html(node_t *root, name_table_t name_table[MAX_NAME_TABLES_QUANTITY], const char fname[], const char pic_name[])
{
    FILE *png = NULL;
    if (pic_num == 0)
        png = fopen(fname, "w");
    else
        png = fopen(fname, "a");

    if (png == NULL)
    {
        PRINT_COLOR(EXTRA_RED_, "UNAVAILABLE FILE: <%s>, while doing prepare_png\n", fname);
        return 0;
    }

    pic_num++;

    char pic_file_name[MAX_FILE_NAME_LEN] = {};
    sprintf(pic_file_name, "txt_files/%s%d.txt", pic_name, pic_num);

    char png_file_name[MAX_FILE_NAME_LEN] = {};
    sprintf(png_file_name, "png_files/%s%d.png", pic_name, pic_num);


    prepare_png(root, name_table, pic_file_name);
    char system_command[MAX_COMMAND_NAME_LEN] = {};
    sprintf(system_command, "dot %s -Tpng -o %s", pic_file_name, png_file_name);
    system(system_command);

    fprintf(png, "<img src=%s width=1200px>\n", png_file_name);

    fclose(png);

    return 1;
}

void dump_num(FILE *png, node_t *root)
{
    fprintf(png, "node%d [shape=box; style = filled; fillcolor = \"#6224c7\"; color = \"#000000\";\n", node_num);
    fprintf(png, "  label = \"%lg\"; ]\n\n", root->value.number);
}

#define PRINT_VAR_NODE_(x) {\
    fprintf(png, "node%d [shape=triangle; style = filled; fillcolor = \"#27d921\"; color = \"#000000\";\n", node_num);\
    fprintf(png, "  label = \"%s\"; ]\n\n", x);\
}

void dump_var(FILE *png, node_t *root, name_table_t name_table[MAX_NAME_TABLES_QUANTITY])
{
    int id = root->value.var;
    PRINT_VAR_NODE_(name_table[id / MAX_NAMES_QUANTITY].names[id % MAX_NAMES_QUANTITY]);
}

#undef PRINT_VAR_NODE_

void dump_op(FILE *png, node_t *root)
{
    fprintf(png, "node%d [shape=circle; style = filled; fillcolor = \"#bdc951\"; color = \"#000000\";\n", node_num);\
    fprintf(png, "  label = \"%s\"; ]\n\n", operations[root->value.op - 1].name);\
}


void dump_val(FILE *png, name_table_t name_table[MAX_NAME_TABLES_QUANTITY], node_t *root)
{
    switch (root->type)
    {
        case NUM:
                 {
                    dump_num(png, root);

                    break;
                 }
        case VAR:
                 {
                    dump_var(png, root, name_table);

                    break;
                 }
        case OP :
                 {
                    dump_op(png, root);

                    break;
                 }
        case SST :
                 {
                    fprintf(png, "node%d [shape=circle; style = filled; fillcolor = \"#39e6b5\"; color = \"#000000\";\n", node_num);
                    fprintf(png, "  label = \"%c\"; ]\n\n", root->value.sub);
                 }
    }
}

void do_substitutions(node_t **root, bool allow)
{
    if (*root == NULL)
        return;

    if (allow && get_node_leafs(*root) >= SUBSTITUTION_REASON)
    {
        int idx = find_free_sub();

        if (idx >= 0)
        {
            substitutions[idx] = copy_node(*root, NULL);
            tree_dtor(*root);
            *root = _SST(idx + 'A');
            set_parent(*root);
            return;
        }
    }

    do_substitutions(&(*root)->left_child, true);
    do_substitutions(&(*root)->right_child, true);
    return;
}

void tex_dump_type(FILE *tex, node_t **root)
{
    switch ((*root)->type)
    {
        case NUM:
        {
            if ((*root)->value.number < -EPSILON)
            {
                fprintf(tex, "(%lg)", (*root)->value.number);

                break;
            }
            fprintf(tex, "{%lg}", (*root)->value.number);

            break;
        }
        case VAR:
        {
            var_latex_dump(tex, root);

            break;
        }
        case OP:
        {
            op_latex_dump(tex, root);

            break;
        }
        case SST:
        {
            sst_latex_dump(tex, root);
        }
    }
}

void sst_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "{%c}", (*root)->value.sub);
}

void sub_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "(");
    tex_dump_type(tex, &(*root)->left_child);
    fprintf(tex, "-");
    tex_dump_type(tex, &(*root)->right_child);
    fprintf(tex, ")");
    operations[SUB - 1].met_in_equation = true;
}

void add_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "(");
    tex_dump_type(tex, &(*root)->left_child);
    fprintf(tex, "+");
    tex_dump_type(tex, &(*root)->right_child);
    fprintf(tex, ")");
    operations[ADD - 1].met_in_equation = true;
}

void mul_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "{");
    tex_dump_type(tex, &(*root)->left_child);
    fprintf(tex, "\\cdot");
    tex_dump_type(tex, &(*root)->right_child);
    fprintf(tex, "}");
    operations[MUL - 1].met_in_equation = true;
}

void div_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "\\frac");
    fprintf(tex, "{");
    tex_dump_type(tex, &(*root)->left_child);
    fprintf(tex, "}{");
    tex_dump_type(tex, &(*root)->right_child);
    fprintf(tex, "}");
    operations[DIV - 1].met_in_equation = true;
}

void exp_latex_dump(FILE *tex, node_t **root)
{
    if ((*root)->left_child->type == NUM && is_zero((*root)->left_child->value.number - exp(1)))
    {
        fprintf(tex, "e^");
    }
    else
    {
        fprintf(tex, "(");
        tex_dump_type(tex, &(*root)->left_child);
        fprintf(tex, ")^");
    }

    if ((*root)->right_child->type == NUM && is_zero((*root)->right_child->value.number - exp(1)))
    {
        fprintf(tex, "{e}");
    }
    else
    {
        fprintf(tex, "{");
        tex_dump_type(tex, &(*root)->right_child);
        fprintf(tex, "}");
    }
    operations[EXP - 1].met_in_equation = true;
}

void cos_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "\\cos(");
    tex_dump_type(tex, &(*root)->left_child);
    fprintf(tex, ")");
    operations[COS - 1].met_in_equation = true;
}

void sin_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "\\sin(");
    tex_dump_type(tex, &(*root)->left_child);
    fprintf(tex, ")");
    operations[SIN - 1].met_in_equation = true;
}

void tan_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "\\tan(");
    tex_dump_type(tex, &(*root)->left_child);
    fprintf(tex, ")");
    operations[TAN - 1].met_in_equation = true;
}

void cot_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "\\cot(");
    tex_dump_type(tex, &(*root)->left_child);
    fprintf(tex, ")");
    operations[COT - 1].met_in_equation = true;
}

void arccos_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "\\cos^{-1}(");
    tex_dump_type(tex, &(*root)->left_child);
    fprintf(tex, ")");
    operations[ARCCOS - 1].met_in_equation = true;
}

void arcsin_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "\\sin^{-1}(");
    tex_dump_type(tex, &(*root)->left_child);
    fprintf(tex, ")");
    operations[ARCSIN - 1].met_in_equation = true;
}

void arctan_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "\\tan^{-1}(");
    tex_dump_type(tex, &(*root)->left_child);
    fprintf(tex, ")");
    operations[ARCTAN - 1].met_in_equation = true;
}

void arccot_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "\\cot^{-1}(");
    tex_dump_type(tex, &(*root)->left_child);
    fprintf(tex, ")");
    operations[ARCCOT - 1].met_in_equation = true;
}

void ch_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "\\cosh(");
    tex_dump_type(tex, &(*root)->left_child);
    fprintf(tex, ")");
    operations[CH - 1].met_in_equation = true;
}

void sh_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "\\sinh(");
    tex_dump_type(tex, &(*root)->left_child);
    fprintf(tex, ")");
    operations[SH - 1].met_in_equation = true;
}

void th_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "\\tanh(");
    tex_dump_type(tex, &(*root)->left_child);
    fprintf(tex, ")");
    operations[TH - 1].met_in_equation = true;
}

void cth_latex_dump(FILE *tex, node_t **root)
{
    fprintf(tex, "\\coth(");
    tex_dump_type(tex, &(*root)->left_child);
    fprintf(tex, ")");
    operations[CTH - 1].met_in_equation = true;
}

void log_latex_dump(FILE *tex, node_t **root)
{
    if ((*root)->left_child->type == NUM && is_zero((*root)->left_child->value.number - exp(1)))
    {
        fprintf(tex, "\\ln(");
    }
    else
    {
        fprintf(tex, "\\log");
        fprintf(tex, "_{");
        tex_dump_type(tex, &(*root)->left_child);
        fprintf(tex, "}(");
    }

    if ((*root)->right_child->type == NUM && is_zero((*root)->right_child->value.number - exp(1)))
    {
        fprintf(tex, "e)");
    }
    else
    {
        tex_dump_type(tex, &(*root)->right_child);
        fprintf(tex, ")");
    }
}

void tex_dump_sub(FILE *tex, node_t *root)
{
    node_t *copy = _CN;
    do_substitutions(&copy, false);

    fprintf(tex, "$");
    tex_dump_type(tex, &copy);
    fprintf(tex, "$");

    tree_dtor(copy);
}

void op_latex_dump(FILE *tex, node_t **root)
{
    operations[(*root)->value.op - 1].latex_f(tex, root);
}

void var_latex_dump(FILE *tex, node_t **root)
{
    switch ((*root)->value.var)
    {
        case 'x': fprintf(tex, "{%c}", 'x'); break;
        case 'y': fprintf(tex, "{%c}", 'y'); break;
        case 'z': fprintf(tex, "{%c}", 'z'); break;
        default : break;
    }
}

int find_free_sub(void)
{
    int idx = -1;

    for (int i = 0; i < ENG_ALPHABET_POWER; i++)
    {
        if (substitutions[i] == NULL)
        {
            idx = i;

            return idx;
        }
    }

    return idx;
}

void clear_substitutions(void)
{
    for (size_t i = 0; i < ENG_ALPHABET_POWER; i++)
    {
        if (substitutions[i] != NULL)
        {
            tree_dtor(substitutions[i]);
            substitutions[i] = NULL;
        }
    }
}

void latex_dump_substitutions(FILE *tex)
{
    for (size_t i = 0; i < ENG_ALPHABET_POWER; i++)
    {
        if (substitutions[i] != NULL)
        {
            fprintf(tex, "${%c} = ", 'A' + (int)i);
            tex_dump_type(tex, &substitutions[i]);
            fprintf(tex, "$\\\\\n");
        }
    }
    clear_substitutions();
}

void print_tree(FILE *fp, const node_t *root, name_table_t names[MAX_NAME_TABLES_QUANTITY])
{
    assert(fp);
    assert(names);

    if (root == NULL)
    {
        fputs("NULL", fp);
        return;
    }

    switch (root->type)
    {
        case NUM: fprintf(fp, "%lg", root->value.number); return;
        case VAR:
        {
            int id = root->value.var;
            name_table_t table = names[id / MAX_NAMES_QUANTITY];
            fputs(table.names[id % MAX_NAMES_QUANTITY], fp); return;
        }
        case SST: fputc(root->value.sub, fp); return;
        case OP : break;
    }

    arithmetic_op op = root->value.op;
    const char *name = (op == OPRTN) ? "op" : operations[op - 1].name;

    fprintf(fp, "%s(", name);
    print_tree(fp, root->left_child, names);
    fputs(")(", fp);
    print_tree(fp, root->right_child, names);
    fputc(')', fp);
}