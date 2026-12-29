#include "preorder_traversal.h"

#include <stdlib.h>

#include "tree_node.h"
#include "vec.h"

Vec preorder_traversal(const TreeNode *root) {
    Vec out = {0};
    TreeNode *node = (TreeNode *)root; /* some links change for a while, but all of them are restored */
    while (node) {
        if (!node->left) {
            vec_push(&out, node->val);
            node = node->right;
            continue;
        }
        TreeNode *last = node->left; /* the last node of the left side */
        while (last->right && last->right != node) last = last->right;
        if (!last->right) {
            vec_push(&out, node->val);
            last->right = node; /* the way back */
            node = node->left;
        } else {
            last->right = NULL;
            node = node->right;
        }
    }
    return out;
}
