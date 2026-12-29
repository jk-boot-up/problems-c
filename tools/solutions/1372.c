//// h
/* Returns the largest number of steps down the tree that go left and right in turn, from any node. */
int longest_zigzag(const TreeNode *root);
//// v1
static int walk(const TreeNode *node, bool left) {
    int steps = -1;
    for (; node; left = !left, steps++) node = left ? node->left : node->right;
    return steps;
}

int longest_zigzag(const TreeNode *root) {
    if (!root) return 0;
    int here = imax(walk(root, true), walk(root, false));
    return imax(here, imax(longest_zigzag(root->left), longest_zigzag(root->right)));
}
//// v2
/* left: length of a zigzag that arrived here by a left move; right: by a right move. */
static void dfs(const TreeNode *n, int left, int right, int *best) {
    if (!n) return;
    *best = imax(*best, imax(left, right));
    dfs(n->left, right + 1, 0, best);
    dfs(n->right, 0, left + 1, best);
}

int longest_zigzag(const TreeNode *root) {
    int best = 0;
    dfs(root, 0, 0, &best);
    return best;
}
//// test
static int measure(TreeNode *root) {
    int result = longest_zigzag(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(3, measure(TREE(1, NIL, 1, 1, 1, NIL, NIL, 1, 1, NIL, 1, NIL, NIL, NIL, 1)));
    CHECK_INT(4, measure(TREE(1, 1, 1, NIL, 1, NIL, NIL, 1, 1, NIL, 1)));
    CHECK_INT(0, measure(TREE(1)));
}
