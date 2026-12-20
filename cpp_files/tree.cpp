#include "../h_files/special_types.h"
#include "../h_files/dsl.h"
#include "../h_files/tree.h"

static const int MAX_OPERATION_NAME_LEN = 50;

typedef struct identify
{
    const char name[MAX_OPERATION_NAME_LEN];
    arithmetic_op op;
} identify;

static identify operations[] =
{
    {.name = "log"                       , .op = LOG   },
    {.name = "cos"                       , .op = COS   },
    {.name = "sin"                       , .op = SIN   },
    {.name = "tan"                       , .op = TAN   },
    {.name = "cot"                       , .op = COT   },
    {.name = "arcsin"                    , .op = ARCSIN},
    {.name = "arccos"                    , .op = ARCCOS},
    {.name = "arctan"                    , .op = ARCTAN},
    {.name = "arccot"                    , .op = ARCCOT},
    {.name = "th"                        , .op = TH    },
    {.name = "cth"                       , .op = CTH   },
    {.name = "sh"                        , .op = SH    },
    {.name = "ch"                        , .op = CH    },
    {.name = "ln"                        , .op = LN    },
    {.name = "op"                        , .op = OPRTN },
    {.name = "param"                     , .op = PARAM },
    {.name = "отчислить"                 , .op = INIT  },
    {.name = "МФТИ"                      , .op = END   },
    {.name = "ответ"                     , .op = PRINT },
    {.name = "идешь"                     , .op = GO    },
    {.name = "к"                         , .op = TO    },
    {.name = "доске?"                     , .op = BOARD },
    {.name = "халявы"                    , .op = HALVA },
    {.name = "не"                        , .op = NOT   },
    {.name = "будет"                     , .op = WILL  },
    {.name = "пока"                      , .op = BYE   },
    {.name = "степуха"                   , .op = STEP  },
    {.name = "беспредельный"             , .op = UNCTRL},
    {.name = "монстр"                    , .op = MONSTR},
    {.name = "ща"                        , .op = NOW   },
    {.name = "кокнет"                    , .op = COCK  },
    {.name = "подписывай"                , .op = SIGN  },
    {.name = "ПСЖ"                       , .op = PSG   },
    {.name = "в"                         , .op = VV    },
    {.name = "копейку"                   , .op = KOPEIKU},
    {.name = "из"                        , .op = IZ    },
    {.name = "копейки"                   , .op = KOPEIKI},
    {.name = "взять"                     , .op = TAKE  },
    {.name = "корень"                    , .op = KOREN }
};

arithmetic_op get_complex_op(const char user_input[])
{
    for (size_t i = 0; i < sizeof(operations) / sizeof(identify); i++)
    {
        if (strcmp(user_input, operations[i].name) == 0)
            return operations[i].op;
    }

    return UKS;
} // TODO массив структур: имя слова, номер слова, по этому массиву делаем поиск: 0.линейный , а потом бинарный

bool is_op(const token_t *tokens, int idx, arithmetic_op op)
{
    const node_t *node = tokens[idx].node;
    return node != NULL && node->type == OP && node->value.op == op;
}

node_t * node_ctor(double value, type_t type, node_t *left_child, node_t *right_child)
{
    node_t *tmp = (node_t *) calloc(1, sizeof(node_t));
    if (tmp == NULL)
    {
        PRINT_COLOR(EXTRA_RED_, "MEMORY ALLOCATION ERROR WHILE DOING node_ctor\n");
        return NULL;
    }

    switch (type)
    {
        case OP : tmp->value.op     = (arithmetic_op)value; break;
        case NUM: tmp->value.number = value; break;
        case VAR: tmp->value.var    = (int)value; break;
        case SST: tmp->value.sub    = (int)value; break;
        default : PRINT_COLOR(EXTRA_RED_, "UNKNOWN VALUE TYPE WHILE DOING node_ctor\n"); return NULL;
    }

    tmp->type = type;
    tmp->left_child = left_child;
    tmp->right_child = right_child;
    tmp->parent = NULL;

    return tmp;
}

int tree_dtor(node_t *root)
{
    if (root == NULL)
        return 0;

    if (root->left_child)
        node_dtor(&root->left_child);

    if (root->right_child)
        node_dtor(&root->right_child);

    root->left_child = NULL;
    root->right_child = NULL;
    root->parent = NULL;
    free(root);

    return 1;
}

int node_dtor(node_t **node)
{
    assert(node);

    if ((*node) == NULL)
        return 1;

    node_dtor(&(*node)->left_child);
    node_dtor(&(*node)->right_child);

    (*node)->parent = NULL;

    node_t *tmp = *node;
    *node = NULL;
    free(tmp);

    return 1;
}

bool is_unary(node_t *node)
{
    if (is_op(node))
        return node->value.op == COS || node->value.op == SIN || node->value.op == TAN || node->value.op == COT ||
            node->value.op == ARCCOS || node->value.op == ARCSIN || node->value.op == ARCTAN || node->value.op == ARCCOT
            || node->value.op == SH || node->value.op == CH || node->value.op == TH || node->value.op == CTH || node->value.op == SQRT;

    return false;
}

node_t *copy_node(const node_t *node, node_t *parent)
{
    if (node == NULL)
        return NULL;

    node_t *tmp = (node_t *) calloc(1, sizeof(node_t));
    if (tmp == NULL)
    {
        PRINT_COLOR(EXTRA_RED_, "MEMORY ALLOCATION ERROR WHILE DOING copy_ctor\n");
        return NULL;
    }

    tmp->parent = parent;
    tmp->value = node->value;
    tmp->type = node->type;

    tmp->left_child = copy_node(node->left_child, tmp);
    tmp->right_child = copy_node(node->right_child, tmp);

    return tmp;
}

void set_parent(node_t *root)
{
    if (root->left_child != NULL)
    {
        root->left_child->parent = root;
        set_parent(root->left_child);
    }

    if (root->right_child != NULL)
    {
        root->right_child->parent = root;
        set_parent(root->right_child);
    }
}

bool is_num(node_t *node)
{
    if (node == NULL)
        return false;
    return node->type == NUM;
}

bool is_op(node_t *node)
{
    return node->type == OP;
}

bool node_is_number(node_t *node, double num)
{
    return node->type == NUM && is_zero(node->value.number - num);
}
