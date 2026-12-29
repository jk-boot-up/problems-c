#include "invert_binary_tree.h"

#include <stdlib.h>

#include "tree_node.h"

TreeNode *invert_tree(TreeNode *root) {
    if (!root) return NULL;
    TreeNode **queue = malloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    queue[tail++] = root;
    while (head < tail) {
        TreeNode *n = queue[head++], *t = n->left;
        n->left = n->right;
        n->right = t;
        if (n->left) queue[tail++] = n->left;
        if (n->right) queue[tail++] = n->right;
    }
    free(queue);
    return root;
}
