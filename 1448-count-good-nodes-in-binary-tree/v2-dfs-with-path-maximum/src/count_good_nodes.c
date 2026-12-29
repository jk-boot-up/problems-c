#include "count_good_nodes.h"

#include <limits.h>

#include "tree_node.h"
#include "util.h"

static int dfs(const TreeNode *n, int max_so_far) {
    if (!n) return 0;
    int good = n->val >= max_so_far, m = imax(max_so_far, n->val);
    return good + dfs(n->left, m) + dfs(n->right, m);
}

int good_nodes(const TreeNode *root) {
    return dfs(root, INT_MIN);
}
