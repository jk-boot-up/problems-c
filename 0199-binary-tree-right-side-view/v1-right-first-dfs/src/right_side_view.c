#include "right_side_view.h"

#include "tree_node.h"
#include "vec.h"

static void dfs(const TreeNode *n, int depth, Vec *out) {
    if (!n) return;
    if (depth == out->len) vec_push(out, n->val); /* the first node we meet on this level */
    dfs(n->right, depth + 1, out);
    dfs(n->left, depth + 1, out);
}

Vec right_side_view(const TreeNode *root) {
    Vec out = {0};
    dfs(root, 0, &out);
    return out;
}
