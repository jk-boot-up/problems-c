//// h
/*
 * Removes one edge of the tree (at least 2 nodes). Returns the largest product of the sums of both parts, modulo
 * 1,000,000,007.
 */
int max_product(const TreeNode *root);
//// v1
static long long sum(const TreeNode *t) { return t ? t->val + sum(t->left) + sum(t->right) : 0; }

static void visit(const TreeNode *t, long long total, long long *best) {
    if (!t) return;
    long long part = sum(t);
    *best = lmax(*best, part * (total - part));
    visit(t->left, total, best);
    visit(t->right, total, best);
}

int max_product(const TreeNode *root) {
    long long best = 0;
    visit(root, sum(root), &best);
    return (int)(best % 1000000007);
}
//// v2
/* Returns the sum of the subtree and adds the sums of all subtrees in it to the list. */
static int sum(const TreeNode *t, Vec *sums) {
    if (!t) return 0;
    int s = t->val + sum(t->left, sums) + sum(t->right, sums);
    vec_push(sums, s);
    return s;
}

int max_product(const TreeNode *root) {
    Vec sums = {0};
    long long total = sum(root, &sums), best = 0;
    for (int i = 0; i < sums.len; i++) best = lmax(best, sums.data[i] * (total - sums.data[i]));
    vec_free(&sums);
    return (int)(best % 1000000007);
}
//// test
static void check(int expected, TreeNode *root) {
    CHECK_INT(expected, max_product(root));
    tree_free(root);
}

TEST(examples) {
    check(110, TREE(1, 2, 3, 4, 5, 6));
    check(90, TREE(1, NIL, 2, 3, 4, NIL, NIL, 5, 6));
    check(1, TREE(1, 1));
}
