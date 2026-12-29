#include "merge_two_binary_trees.h"

#include <stdlib.h>

#include "tree_node.h"

TreeNode *merge_trees(TreeNode *root1, TreeNode *root2) {
    if (!root1) return root2;
    if (!root2) return root1;
    root1->val += root2->val;
    root1->left = merge_trees(root1->left, root2->left);
    root1->right = merge_trees(root1->right, root2->right);
    free(root2); /* its children have a new parent */
    return root1;
}
