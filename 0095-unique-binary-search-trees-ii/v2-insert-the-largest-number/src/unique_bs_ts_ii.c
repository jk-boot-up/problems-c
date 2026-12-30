#include "unique_bs_ts_ii.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

static TreeNode *copy_tree(const TreeNode *t) {
    return t ? tree_node(t->val, copy_tree(t->left), copy_tree(t->right)) : NULL;
}

/* Returns a copy of the tree in which x stands on the way to the right, at this depth. */
static TreeNode *insert(const TreeNode *tree, int depth, int x) {
    if (depth == 0) return tree_node(x, copy_tree(tree), NULL);
    return tree_node(tree->val, copy_tree(tree->left), insert(tree->right, depth - 1, x));
}

TreeNode **generate_trees(int n, int *count) {
    TreeNode **trees = xcalloc(1, sizeof *trees); /* one empty tree */
    int size = 1;
    for (int x = 1; x <= n; x++) {
        TreeNode **larger = xmalloc((size_t)(size * x) * sizeof *larger); /* a tree has at most x places */
        int len = 0;
        for (int i = 0; i < size; i++) {
            int places = 1;
            for (const TreeNode *node = trees[i]; node; node = node->right) places++;
            for (int depth = 0; depth < places; depth++) larger[len++] = insert(trees[i], depth, x);
            tree_free(trees[i]);
        }
        free(trees);
        trees = larger;
        size = len;
    }
    *count = size;
    return trees;
}
