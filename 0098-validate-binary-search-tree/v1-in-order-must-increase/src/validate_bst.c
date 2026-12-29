#include "validate_bst.h"

#include <stdbool.h>
#include <stdlib.h>

#include "tree_node.h"

static bool inorder(const TreeNode *n, const TreeNode **prev) {
    if (!n) return true;
    if (!inorder(n->left, prev)) return false;
    if (*prev && n->val <= (*prev)->val) return false;
    *prev = n;
    return inorder(n->right, prev);
}

bool is_valid_bst(const TreeNode *root) {
    const TreeNode *prev = NULL;
    return inorder(root, &prev);
}
