//// h
/* Returns the largest sum of the values on a path between any two nodes (or a single node) of a non-empty tree. */
int max_path_sum(const TreeNode *root);
//// v1
/* Best sum of a path that starts at the node and only goes down. */
static int down(const TreeNode *node) {
    if (!node) return 0;
    return node->val + imax(0, imax(down(node->left), down(node->right)));
}

int max_path_sum(const TreeNode *root) {
    int best = root->val + imax(0, down(root->left)) + imax(0, down(root->right));
    if (root->left) best = imax(best, max_path_sum(root->left));
    if (root->right) best = imax(best, max_path_sum(root->right));
    return best;
}
//// v2
/* Returns the best sum of a path going down from n, and updates *best with the paths whose top is n. */
static int gain(const TreeNode *n, int *best) {
    if (!n) return 0;
    int left = imax(0, gain(n->left, best));
    int right = imax(0, gain(n->right, best));
    *best = imax(*best, n->val + left + right);
    return n->val + imax(left, right);
}

int max_path_sum(const TreeNode *root) {
    int best = INT_MIN;
    gain(root, &best);
    return best;
}
//// test
static int max_and_free(TreeNode *root) {
    int max = max_path_sum(root);
    tree_free(root);
    return max;
}

TEST(small) {
    CHECK_INT(6, max_and_free(TREE(1, 2, 3)));
}

TEST(avoids_root) {
    CHECK_INT(42, max_and_free(TREE(-10, 9, 20, NIL, NIL, 15, 7)));
}

TEST(all_negative) {
    CHECK_INT(-3, max_and_free(TREE(-3)));
    CHECK_INT(-1, max_and_free(TREE(-2, -1)));
}
