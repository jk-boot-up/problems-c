#include "lowest_common_ancestor_bst.h"

#include <stdbool.h>

#include "tree_node.h"

TreeNode *lowest_common_ancestor(TreeNode *root, const TreeNode *p, const TreeNode *q) {
    TreeNode *n = root;
    while (true) {
        if (p->val < n->val && q->val < n->val) n = n->left;
        else if (p->val > n->val && q->val > n->val) n = n->right;
        else return n;
    }
}
