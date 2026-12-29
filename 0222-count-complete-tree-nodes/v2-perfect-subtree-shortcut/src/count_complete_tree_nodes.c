#include "count_complete_tree_nodes.h"

#include "tree_node.h"

int count_nodes(const TreeNode *root) {
    if (!root) return 0;
    int left = 0, right = 0;
    for (const TreeNode *n = root; n; n = n->left) left++;
    for (const TreeNode *n = root; n; n = n->right) right++;
    if (left == right) return (1 << left) - 1; /* a perfect tree */
    return 1 + count_nodes(root->left) + count_nodes(root->right);
}
