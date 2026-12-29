//// h
/* Returns the largest sum of nodes no two of which are parent and child. */
int rob(const TreeNode *root);
//// v1
int rob(const TreeNode *root) {
    if (!root) return 0;
    const TreeNode *l = root->left, *r = root->right;
    int with = root->val;
    if (l) with += rob(l->left) + rob(l->right);
    if (r) with += rob(r->left) + rob(r->right);
    return imax(with, rob(l) + rob(r));
}
//// v2
typedef struct {
    int take; /* best if this node is robbed */
    int skip; /* best if it is not */
} Best;

static Best dfs(const TreeNode *n) {
    if (!n) return (Best){0, 0};
    Best l = dfs(n->left), r = dfs(n->right);
    return (Best){n->val + l.skip + r.skip, imax(l.take, l.skip) + imax(r.take, r.skip)};
}

int rob(const TreeNode *root) {
    Best best = dfs(root);
    return imax(best.take, best.skip);
}
//// test
TEST(examples) {
    TreeNode *a = TREE(3, 2, 3, NIL, 3, NIL, 1), *b = TREE(3, 4, 5, 1, 3, NIL, 1);
    CHECK_INT(7, rob(a));
    CHECK_INT(9, rob(b));
    tree_free(a);
    tree_free(b);
}
