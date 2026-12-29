//// h
/* Returns the deepest node that has both p and q below it; a node counts as below itself. */
TreeNode *lowest_common_ancestor(TreeNode *root, const TreeNode *p, const TreeNode *q);
//// v1
static long long address(const TreeNode *n) { return (long long)(intptr_t)n; }

/* Stores the parent of every node below n. */
static void link_parents(const TreeNode *n, HashMap *parent) {
    const TreeNode *children[] = {n->left, n->right};
    for (int i = 0; i < 2; i++) {
        if (!children[i]) continue;
        map_put(parent, address(children[i]), address(n));
        link_parents(children[i], parent);
    }
}

TreeNode *lowest_common_ancestor(TreeNode *root, const TreeNode *p, const TreeNode *q) {
    HashMap parent = {0}, ancestors = {0};
    link_parents(root, &parent);
    for (long long a = address(p); a; a = map_get(&parent, a, 0)) map_add(&ancestors, a);
    long long b = address(q);
    while (!map_has(&ancestors, b)) b = map_get(&parent, b, 0);
    map_free(&parent);
    map_free(&ancestors);
    return (TreeNode *)(intptr_t)b;
}
//// v2
TreeNode *lowest_common_ancestor(TreeNode *root, const TreeNode *p, const TreeNode *q) {
    if (!root || root == p || root == q) return root;
    TreeNode *left = lowest_common_ancestor(root->left, p, q);
    TreeNode *right = lowest_common_ancestor(root->right, p, q);
    if (left && right) return root;
    return left ? left : right;
}
//// test
static int ancestor_of(int p, int q) {
    TreeNode *root = TREE(3, 5, 1, 6, 2, 0, 8, NIL, NIL, 7, 4);
    int val = lowest_common_ancestor(root, tree_find(root, p), tree_find(root, q))->val;
    tree_free(root);
    return val;
}

TEST(different_sides) {
    CHECK_INT(3, ancestor_of(5, 1));
}

TEST(ancestor_of_itself) {
    CHECK_INT(5, ancestor_of(5, 4));
}

TEST(deep_pair) {
    CHECK_INT(2, ancestor_of(7, 4));
}
