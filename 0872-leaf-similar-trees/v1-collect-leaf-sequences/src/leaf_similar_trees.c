#include "leaf_similar_trees.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "tree_node.h"
#include "vec.h"

static void leaves(const TreeNode *n, Vec *out) {
    if (!n) return;
    if (!n->left && !n->right) vec_push(out, n->val);
    leaves(n->left, out);
    leaves(n->right, out);
}

bool leaf_similar(const TreeNode *root1, const TreeNode *root2) {
    Vec a = {0}, b = {0};
    leaves(root1, &a);
    leaves(root2, &b);
    bool same = a.len == b.len && memcmp(a.data, b.data, (size_t)a.len * sizeof *a.data) == 0;
    vec_free(&a);
    vec_free(&b);
    return same;
}
