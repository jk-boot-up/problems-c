#include "house_robber_iii.h"

#include "tree_node.h"
#include "util.h"

int rob(const TreeNode *root) {
    if (!root) return 0;
    const TreeNode *l = root->left, *r = root->right;
    int with = root->val;
    if (l) with += rob(l->left) + rob(l->right);
    if (r) with += rob(r->left) + rob(r->right);
    return imax(with, rob(l) + rob(r));
}
