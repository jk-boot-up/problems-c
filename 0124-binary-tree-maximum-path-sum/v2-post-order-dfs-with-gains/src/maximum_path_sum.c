#include "maximum_path_sum.h"

#include <limits.h>

#include "tree_node.h"
#include "util.h"

/* Returns the best sum of a path going down from n, and updates *best with the paths whose top is n. */
static int gain(const TreeNode *n, int *best) {
    if (!n) return 0;
    int left = imax(0, gain(n->left, best));
    int right = imax(0, gain(n->right, best));
    *best = imax(*best, n->val + left + right);
    return n->val + imax(left, right);
}

int max_path_sum(const TreeNode *root) {
    int best = INT_MIN;
    gain(root, &best);
    return best;
}
