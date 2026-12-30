#include "sorted_array_to_bst.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

typedef struct {
    TreeNode *node; /* the node that gets the middle of nums[from..to] */
    int from, to;
} Part;

TreeNode *sorted_array_to_bst(const int *nums, int n) {
    if (n == 0) return NULL;
    Part *queue = xmalloc((size_t)n * sizeof *queue);
    int head = 0, tail = 0;
    TreeNode *root = tree_node(0, NULL, NULL);
    queue[tail++] = (Part){root, 0, n - 1};
    while (head < tail) {
        Part part = queue[head++];
        int middle = part.from + (part.to - part.from) / 2;
        part.node->val = nums[middle];
        if (part.from < middle) {
            part.node->left = tree_node(0, NULL, NULL);
            queue[tail++] = (Part){part.node->left, part.from, middle - 1};
        }
        if (middle < part.to) {
            part.node->right = tree_node(0, NULL, NULL);
            queue[tail++] = (Part){part.node->right, middle + 1, part.to};
        }
    }
    free(queue);
    return root;
}
