#include "same_tree.h"

#include <stdbool.h>

#include "tree_node.h"

bool is_same_tree(const TreeNode *p, const TreeNode *q) {
    if (!p || !q) return p == q;
    return p->val == q->val && is_same_tree(p->left, q->left) && is_same_tree(p->right, q->right);
}
