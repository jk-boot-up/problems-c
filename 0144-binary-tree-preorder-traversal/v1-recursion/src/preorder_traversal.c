#include "preorder_traversal.h"

#include "tree_node.h"
#include "vec.h"

static void visit(const TreeNode *node, Vec *out) {
    if (!node) return;
    vec_push(out, node->val);
    visit(node->left, out);
    visit(node->right, out);
}

Vec preorder_traversal(const TreeNode *root) {
    Vec out = {0};
    visit(root, &out);
    return out;
}
