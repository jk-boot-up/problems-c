#include "unique_bs_ts_ii.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

typedef struct {
    TreeNode **data;
    int len, cap;
} Trees;

static void add(Trees *trees, TreeNode *tree) {
    if (trees->len == trees->cap) {
        trees->cap = 2 * trees->cap + 1;
        trees->data = xrealloc(trees->data, (size_t)trees->cap * sizeof *trees->data);
    }
    trees->data[trees->len++] = tree;
}

static void release(Trees *trees) {
    for (int i = 0; i < trees->len; i++) tree_free(trees->data[i]);
    free(trees->data);
}

static TreeNode *copy_tree(const TreeNode *t) {
    return t ? tree_node(t->val, copy_tree(t->left), copy_tree(t->right)) : NULL;
}

static Trees build(int lo, int hi) {
    Trees out = {0};
    if (lo > hi) add(&out, NULL);
    for (int root = lo; root <= hi; root++) {
        Trees left = build(lo, root - 1), right = build(root + 1, hi);
        for (int i = 0; i < left.len; i++) {
            for (int j = 0; j < right.len; j++) {
                add(&out, tree_node(root, copy_tree(left.data[i]), copy_tree(right.data[j])));
            }
        }
        release(&left);
        release(&right);
    }
    return out;
}

TreeNode **generate_trees(int n, int *count) {
    Trees trees = build(1, n);
    *count = trees.len;
    return trees.data;
}
