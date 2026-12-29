#include "maximum_depth.h"

#include "tree_node.h"
#include "util.h"

int max_depth(const TreeNode *root) {
    if (!root) return 0;
    return 1 + imax(max_depth(root->left), max_depth(root->right));
}
