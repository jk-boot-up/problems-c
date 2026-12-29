#include "minimum_difference_bst.h"

#include <limits.h>
#include <stdlib.h>

#include "tree_node.h"
#include "util.h"

static void inorder(const TreeNode *n, const TreeNode **prev, int *best) {
    if (!n) return;
    inorder(n->left, prev, best);
    if (*prev) *best = imin(*best, n->val - (*prev)->val);
    *prev = n;
    inorder(n->right, prev, best);
}

int get_minimum_difference(const TreeNode *root) {
    const TreeNode *prev = NULL;
    int best = INT_MAX;
    inorder(root, &prev, &best);
    return best;
}
