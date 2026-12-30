//// h
/*
 * Returns all search trees with the values 1 to n (n >= 1) in an array and stores their number in count. The trees share no
 * nodes. The caller frees the trees and the array.
 */
TreeNode **generate_trees(int n, int *count);
//// v1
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
//// v2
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
//// sub
(subtrees are shared between results, which is fine because they are never modified) => (each result gets its own copy of the subtrees, so that every tree can be freed on its own)
Only the nodes above the new one are copied; all other parts are shared by several trees. => Every new tree is a full copy, so that it can be freed on its own.
each with up to `n` copied nodes. => each with `n` copied nodes.
//// test
TEST(three) {
    const char *expected[] = {"[1,null,2,null,3]", "[1,null,3,2]", "[2,1,3]", "[3,1,null,null,2]", "[3,2,null,1]"};
    int count, found[5] = {0};
    TreeNode **trees = generate_trees(3, &count);
    CHECK_INT(5, count);
    for (int i = 0; i < count; i++) {
        /* the shape follows from the root and its neighbours */
        const TreeNode *t = trees[i];
        int shape = t->val == 2 ? 2 : t->val == 1 ? (t->right->left ? 1 : 0) : t->left->right ? 3 : 4;
        found[shape]++;
        CHECK_TREE(expected[shape], trees[i]);
    }
    CHECK_ARR(found, 5, 1, 1, 1, 1, 1);
    free(trees);
}

TEST(catalan_counts) {
    int expected[] = {0, 1, 2, 5, 14, 42};
    for (int n = 1; n <= 5; n++) {
        int count;
        TreeNode **trees = generate_trees(n, &count);
        CHECK_INT(expected[n], count);
        for (int i = 0; i < count; i++) tree_free(trees[i]);
        free(trees);
    }
}
