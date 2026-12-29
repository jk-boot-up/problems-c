#include "average_of_subtree.h"

#include "tree_node.h"

typedef struct {
    int sum, size;
} Subtree;

static Subtree measure(const TreeNode *t, int *count) {
    if (!t) return (Subtree){0, 0};
    Subtree l = measure(t->left, count), r = measure(t->right, count);
    Subtree all = {l.sum + r.sum + t->val, l.size + r.size + 1};
    *count += t->val == all.sum / all.size;
    return all;
}

int average_of_subtree(const TreeNode *root) {
    int count = 0;
    measure(root, &count);
    return count;
}
