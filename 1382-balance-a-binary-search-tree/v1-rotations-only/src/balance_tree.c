#include "balance_tree.h"

#include "tree_node.h"

/* Rotates left at every second node of the chain below top, count times. */
static void fold(TreeNode *top, int count) {
    TreeNode *above = top;
    for (int i = 0; i < count; i++) {
        TreeNode *node = above->right, *next = node->right;
        node->right = next->left;
        next->left = node;
        above->right = next;
        above = next;
    }
}

TreeNode *balance_bst(TreeNode *root) {
    TreeNode top = {.right = root};
    int size = 0;
    for (TreeNode *tail = &top; tail->right;) {
        TreeNode *node = tail->right, *left = node->left;
        if (!left) {
            tail = node;
            size++;
        } else { /* rotate right */
            node->left = left->right;
            left->right = node;
            tail->right = left;
        }
    }
    int full = 1; /* size of the largest perfect tree that fits */
    while (2 * full + 1 <= size) full = 2 * full + 1;
    fold(&top, size - full);
    for (int count = full / 2; count > 0; count /= 2) fold(&top, count);
    return top.right;
}
