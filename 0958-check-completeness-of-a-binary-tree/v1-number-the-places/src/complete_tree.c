#include "complete_tree.h"

#include <stdbool.h>

#include "tree_node.h"

static bool fits(const TreeNode *t, int place, int size) {
    return !t || (place <= size && fits(t->left, 2 * place, size) && fits(t->right, 2 * place + 1, size));
}

bool is_complete_tree(const TreeNode *root) { return fits(root, 1, tree_size(root)); }
