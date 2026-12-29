//// h
/* Returns the number of downward paths, from any node to any node below it, whose sum is target_sum. */
int path_sum(const TreeNode *root, int target_sum);
//// v1
/* Paths that begin at this node and have the sum left. */
static int from(const TreeNode *node, long long left) {
    if (!node) return 0;
    left -= node->val;
    return (left == 0) + from(node->left, left) + from(node->right, left);
}

int path_sum(const TreeNode *root, int target_sum) {
    if (!root) return 0;
    return from(root, target_sum) + path_sum(root->left, target_sum) + path_sum(root->right, target_sum);
}
//// v2
/* prefix counts the sums from the root to each node above this one. */
static int dfs(const TreeNode *n, long long sum, int target, HashMap *prefix) {
    if (!n) return 0;
    sum += n->val;
    int count = (int)map_get(prefix, sum - target, 0);
    ++*map_at(prefix, sum);
    count += dfs(n->left, sum, target, prefix) + dfs(n->right, sum, target, prefix);
    --*map_at(prefix, sum);
    return count;
}

int path_sum(const TreeNode *root, int target_sum) {
    HashMap prefix = {0};
    map_put(&prefix, 0, 1);
    int count = dfs(root, 0, target_sum, &prefix);
    map_free(&prefix);
    return count;
}
//// test
static int count_and_free(TreeNode *root, int target) {
    int result = path_sum(root, target);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(3, count_and_free(TREE(10, 5, -3, 3, 2, NIL, 11, 3, -2, NIL, 1), 8));
    CHECK_INT(3, count_and_free(TREE(5, 4, 8, 11, NIL, 13, 4, 7, 2, NIL, NIL, 5, 1), 22));
}

TEST(large_values) {
    TreeNode *root = TREE(1000000000, 1000000000, NIL, 294967296, NIL, 1000000000, NIL, 1000000000, NIL, 1000000000);
    CHECK_INT(0, count_and_free(root, 0));
}
