#include "distribute_coins.h"

#include <stdlib.h>

#include "tree_node.h"

/* Returns the coins minus the nodes of a subtree: so many coins cross the edge above it. */
static int surplus(const TreeNode *node, int *moves) {
    if (!node) return 0;
    int l = surplus(node->left, moves), r = surplus(node->right, moves);
    *moves += abs(l) + abs(r);
    return node->val - 1 + l + r;
}

int distribute_coins(const TreeNode *root) {
    int moves = 0;
    surplus(root, &moves);
    return moves;
}
