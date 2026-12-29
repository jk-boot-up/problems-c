#include "minimum_distance_bst.h"

#include <limits.h>

#include "tree_node.h"
#include "util.h"
#include "vec.h"

static void collect(const TreeNode *node, Vec *values) {
    if (!node) return;
    collect(node->left, values);
    vec_push(values, node->val);
    collect(node->right, values);
}

int min_diff_in_bst(const TreeNode *root) {
    Vec values = {0};
    collect(root, &values);
    int best = INT_MAX;
    for (int i = 1; i < values.len; i++) best = imin(best, values.data[i] - values.data[i - 1]);
    vec_free(&values);
    return best;
}
