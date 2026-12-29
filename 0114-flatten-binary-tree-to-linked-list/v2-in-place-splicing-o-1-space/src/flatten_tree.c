#include "flatten_tree.h"

#include <stdlib.h>

#include "tree_node.h"

void flatten(TreeNode *root) {
    for (TreeNode *cur = root; cur; cur = cur->right) {
        if (cur->left) {
            TreeNode *rightmost = cur->left;
            while (rightmost->right) rightmost = rightmost->right;
            rightmost->right = cur->right;
            cur->right = cur->left;
            cur->left = NULL;
        }
    }
}
