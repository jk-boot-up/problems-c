#include "distribute_coins.h"

#include <stdlib.h>

#include "tree_node.h"

/* Coins minus nodes of a subtree. */
static int balance(const TreeNode *node) {
    return node ? node->val - 1 + balance(node->left) + balance(node->right) : 0;
}

int distribute_coins(const TreeNode *root) {
    if (!root) return 0;
    return abs(balance(root)) + distribute_coins(root->left) + distribute_coins(root->right);
}
