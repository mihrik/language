#include "diff.h"

#define _ADD(node1, node2)  node_ctor(ADD, OP, (node1), (node2))
#define _SUB(node1, node2)  node_ctor(SUB, OP, (node1), (node2))
#define _MUL(node1, node2)  node_ctor(MUL, OP, (node1), (node2))
#define _DIV(node1, node2)  node_ctor(DIV, OP, (node1), (node2))
#define _EXP(node1, node2)  node_ctor(EXP, OP, (node1), (node2))
#define _LOG(node1, node2)  node_ctor(LOG, OP, (node1), (node2))
#define _LN(node1)          node_ctor(LOG, OP, _NUM(exp(1)), (node1))
#define _COS(node1)         node_ctor(COS, OP, (node1), (_NUM(0)))
#define _SIN(node1)         node_ctor(SIN, OP, (node1), (_NUM(0)))
#define _TAN(node1)         node_ctor(TAN, OP, (node1), (_NUM(0)))
#define _COT(node1)         node_ctor(COT, OP, (node1), (_NUM(0)))
#define _CH(node1)          node_ctor(CH, OP, (node1), (_NUM(0)))
#define _SH(node1)          node_ctor(SH, OP, (node1), (_NUM(0)))
#define _TH(node1)          node_ctor(TH, OP, (node1), (_NUM(0)))
#define _CTH(node1)         node_ctor(CTH, OP, (node1), (_NUM(0)))
#define _ARCSIN(node1)      node_ctor(ARCSIN, OP, (node1), (_NUM(0)))
#define _ARCCOS(node1)      node_ctor(ARCCOS, OP, (node1), (_NUM(0)))
#define _ARCCOT(node1)      node_ctor(ARCCOT, OP, (node1), (_NUM(0)))
#define _ARCTAN(node1)      node_ctor(ARCTAN, OP, (node1), (_NUM(0)))
#define _SQRT(node1)        node_ctor(SQRT, OP, (node1), (_NUM(0)))
#define _PRINT(node1)       node_ctor(PRINT, OP, (node1), NULL)
#define _NUM(val)           node_ctor((val), NUM, NULL, NULL)
#define _VAR(val)           node_ctor((val), VAR, NULL, NULL)
#define _SST(val)           node_ctor((val), SST, NULL, NULL)
#define _DL                 diff(node->left_child, var)
#define _DR                 diff(node->right_child, var)
#define _CL                 copy_node(node->left_child, NULL)
#define _CR                 copy_node(node->right_child, NULL)
#define _CN                 copy_node(root, NULL)
#define _COPY(node)         copy_node(node, NULL)
#define _OP(node1, node2)   node_ctor(OPRTN, OP, (node1), (node2));
#define _PARAM(node1, node2)node_ctor(PARAM, OP, (node1), (node2));
#define _EQ(node1, node2)   node_ctor(ASSGN, OP, (node1), (node2));
#define _IF(node1, node2)   node_ctor(IF, OP, (node1), (node2));
#define _WHILE(node1, node2)node_ctor(WHILE, OP, (node1), (node2))
#define _FOR(node1, node2)  node_ctor(FOR, OP, (node1), (node2));
#define _DEF(node1, node2)  node_ctor(DEF, OP, (node1), (node2));
#define _CALL(node1, node2) node_ctor(CALL, OP, (node1), (node2))
#define _RET(node)          node_ctor(RET, OP, (node), NULL)
#define _OBR                node_ctor(OBR, OP, NULL, NULL);
#define _CBR                node_ctor(CBR, OP, NULL, NULL);
#define _END                node_ctor(END, OP, NULL, NULL);
#define _FIGCBR             node_ctor(FIGCBR, OP, NULL, NULL);
#define _FIGOBR             node_ctor(FIGOBR, OP, NULL, NULL);