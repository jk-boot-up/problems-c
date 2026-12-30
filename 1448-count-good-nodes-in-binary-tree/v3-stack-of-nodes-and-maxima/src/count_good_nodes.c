#include "count_good_nodes.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"
#include "util.h"

typedef struct {
    const TreeNode *node;
    int largest; /* largest value above the node */
} Entry;

int good_nodes(const TreeNode *root) {
    Entry *stack = xmalloc((size_t)tree_size(root) * sizeof *stack);
    int size = 0, good = 0;
    stack[size++] = (Entry){root, root->val};
    while (size > 0) {
        Entry e = stack[--size];
        if (e.node->val >= e.largest) good++;
        int largest = imax(e.largest, e.node->val);
        if (e.node->right) stack[size++] = (Entry){e.node->right, largest};
        if (e.node->left) stack[size++] = (Entry){e.node->left, largest};
    }
    free(stack);
    return good;
}
