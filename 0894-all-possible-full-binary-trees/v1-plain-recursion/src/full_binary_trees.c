#include "full_binary_trees.h"

#include <stdlib.h>

#include "alloc.h"
#include "tree_node.h"

static TreeNode *copy_tree(const TreeNode *t) {
    return t ? tree_node(t->val, copy_tree(t->left), copy_tree(t->right)) : NULL;
}

static void release(TreeNode **trees, int count) {
    for (int i = 0; i < count; i++) tree_free(trees[i]);
    free(trees);
}

TreeNode **all_possible_fbt(int n, int *count) {
    TreeNode **trees = xmalloc(sizeof *trees);
    *count = 0;
    if (n == 1) trees[(*count)++] = tree_node(0, NULL, NULL);
    for (int left = 1; left < n - 1 && n % 2 == 1; left += 2) {
        int l_count, r_count;
        TreeNode **l = all_possible_fbt(left, &l_count), **r = all_possible_fbt(n - 1 - left, &r_count);
        trees = xrealloc(trees, (size_t)(*count + l_count * r_count) * sizeof *trees);
        for (int i = 0; i < l_count; i++) {
            for (int j = 0; j < r_count; j++) trees[(*count)++] = tree_node(0, copy_tree(l[i]), copy_tree(r[j]));
        }
        release(l, l_count);
        release(r, r_count);
    }
    return trees;
}
