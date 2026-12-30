#include "univalued_tree.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

bool is_unival_tree(const TreeNode *root) {
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    bool same = true;
    queue[tail++] = root;
    while (head < tail && same) {
        const TreeNode *node = queue[head++];
        same = node->val == root->val;
        if (node->left) queue[tail++] = node->left;
        if (node->right) queue[tail++] = node->right;
    }
    free(queue);
    return same;
}
