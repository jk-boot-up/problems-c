#include "minimum_difference_bst.h"

#include <limits.h>
#include <stdlib.h>

#include "tree_node.h"
#include "util.h"
#include "vec.h"

static void collect(const TreeNode *n, Vec *values) {
    if (!n) return;
    vec_push(values, n->val);
    collect(n->left, values);
    collect(n->right, values);
}

int get_minimum_difference(const TreeNode *root) {
    Vec values = {0};
    collect(root, &values);
    int best = INT_MAX;
    for (int i = 0; i < values.len; i++) {
        for (int j = i + 1; j < values.len; j++) best = imin(best, abs(values.data[i] - values.data[j]));
    }
    vec_free(&values);
    return best;
}
