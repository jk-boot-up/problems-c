//// h
/*
 * Returns all trees with n >= 1 nodes in which every node has 0 or 2 children, and stores their number in count; all values
 * are 0. The trees share no nodes. The caller frees the trees and the array.
 */
TreeNode **all_possible_fbt(int n, int *count);
//// v1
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
//// v2
static TreeNode *copy_tree(const TreeNode *t) {
    return t ? tree_node(t->val, copy_tree(t->left), copy_tree(t->right)) : NULL;
}

TreeNode **all_possible_fbt(int n, int *count) {
    *count = 0;
    if (n % 2 == 0) return xmalloc(sizeof(TreeNode *));
    int last = n / 2; /* index k holds the trees with 2k + 1 nodes */
    TreeNode ***by_size = xmalloc(((size_t)last + 1) * sizeof *by_size);
    int *counts = xcalloc((size_t)last + 1, sizeof *counts);
    by_size[0] = xmalloc(sizeof **by_size);
    by_size[0][counts[0]++] = tree_node(0, NULL, NULL);
    for (int k = 1; k <= last; k++) {
        int total = 0, size = 0;
        for (int left = 0; left < k; left++) total += counts[left] * counts[k - 1 - left];
        by_size[k] = xmalloc((size_t)total * sizeof **by_size);
        for (int left = 0; left < k; left++) {
            int right = k - 1 - left;
            for (int i = 0; i < counts[left]; i++) {
                for (int j = 0; j < counts[right]; j++) {
                    by_size[k][size++] = tree_node(0, copy_tree(by_size[left][i]), copy_tree(by_size[right][j]));
                }
            }
        }
        counts[k] = size;
    }
    TreeNode **result = by_size[last];
    *count = counts[last];
    for (int k = 0; k < last; k++) {
        for (int i = 0; i < counts[k]; i++) tree_free(by_size[k][i]);
        free(by_size[k]);
    }
    free(by_size);
    free(counts);
    return result;
}
//// sub
and the trees share their subtrees, since these are never changed. => and every tree gets its own copies of the subtrees, so that it can be freed on its own.
the number of trees is a Catalan number; each takes constant time thanks to sharing. => the number of trees is a Catalan number, less than 2^n / n, and each has `n` nodes to copy.
one root per tree. => all trees with their nodes.
//// test
static void check(int expected, int n) {
    int count;
    TreeNode **trees = all_possible_fbt(n, &count);
    CHECK_INT(expected, count);
    for (int i = 0; i < count; i++) {
        CHECK_INT(n, tree_size(trees[i]));
        if (n == 3) CHECK_TREE("[0,0,0]", trees[i]);
        else tree_free(trees[i]);
    }
    free(trees);
}

TEST(examples) {
    check(5, 7);
    check(1, 3);
    check(0, 4);
    check(1, 1);
    check(429, 15);
}
