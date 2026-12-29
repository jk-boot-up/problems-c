#include "postorder_traversal.h"

#include "tree_node.h"
#include "vec.h"

static void visit(const TreeNode *node, Vec *out) {
    if (!node) return;
    visit(node->left, out);
    visit(node->right, out);
    vec_push(out, node->val);
}

Vec postorder_traversal(const TreeNode *root) {
    Vec out = {0};
    visit(root, &out);
    return out;
}
