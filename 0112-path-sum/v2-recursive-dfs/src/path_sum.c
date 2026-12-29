#include "path_sum.h"

#include <stdbool.h>

#include "tree_node.h"

bool has_path_sum(const TreeNode *root, int target_sum) {
    if (!root) return false;
    int rest = target_sum - root->val;
    if (!root->left && !root->right) return rest == 0;
    return has_path_sum(root->left, rest) || has_path_sum(root->right, rest);
}
