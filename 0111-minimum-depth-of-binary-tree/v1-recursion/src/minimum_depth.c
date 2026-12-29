#include "minimum_depth.h"

#include "tree_node.h"
#include "util.h"

int min_depth(const TreeNode *root) {
    if (!root) return 0;
    int left = min_depth(root->left), right = min_depth(root->right);
    if (left == 0 || right == 0) return 1 + left + right; /* only the side with a child counts */
    return 1 + imin(left, right);
}
