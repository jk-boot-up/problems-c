#include "diameter_of_binary_tree.h"

#include "tree_node.h"
#include "util.h"

static int height(const TreeNode *node) {
    return node ? 1 + imax(height(node->left), height(node->right)) : 0;
}

int diameter_of_binary_tree(const TreeNode *root) {
    if (!root) return 0;
    int through = height(root->left) + height(root->right);
    return imax(through, imax(diameter_of_binary_tree(root->left), diameter_of_binary_tree(root->right)));
}
