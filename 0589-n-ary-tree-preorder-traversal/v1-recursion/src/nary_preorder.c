#include "nary_preorder.h"

#include "vec.h"

static void visit(const Node *node, Vec *out) {
    vec_push(out, node->val);
    for (int i = 0; i < node->count; i++) visit(&node->children[i], out);
}

Vec preorder(const Node *root) {
    Vec out = {0};
    if (root) visit(root, &out);
    return out;
}
