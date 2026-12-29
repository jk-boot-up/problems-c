#include "count_complete_tree_nodes.h"

#include "tree_node.h"

int count_nodes(const TreeNode *root) {
    return root ? 1 + count_nodes(root->left) + count_nodes(root->right) : 0;
}
