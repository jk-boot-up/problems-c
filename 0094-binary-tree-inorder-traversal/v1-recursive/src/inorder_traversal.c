#include "inorder_traversal.h"

#include "tree_node.h"
#include "vec.h"

static void walk(const TreeNode *n, Vec *out) {
    if (!n) return;
    walk(n->left, out);
    vec_push(out, n->val);
    walk(n->right, out);
}

Vec inorder_traversal(const TreeNode *root) {
    Vec out = {0};
    walk(root, &out);
    return out;
}
