//// h
/* Returns whether the values on some path from the root to a leaf add up to target_sum. */
bool has_path_sum(const TreeNode *root, int target_sum);
//// v1
typedef struct {
    const TreeNode *node;
    int sum; /* from the root to this node */
} Entry;

bool has_path_sum(const TreeNode *root, int target_sum) {
    if (!root) return false;
    Entry *stack = xmalloc((size_t)tree_size(root) * sizeof *stack);
    int size = 0;
    bool found = false;
    stack[size++] = (Entry){root, root->val};
    while (size > 0 && !found) {
        Entry e = stack[--size];
        const TreeNode *left = e.node->left, *right = e.node->right;
        found = !left && !right && e.sum == target_sum;
        if (right) stack[size++] = (Entry){right, e.sum + right->val};
        if (left) stack[size++] = (Entry){left, e.sum + left->val};
    }
    free(stack);
    return found;
}
//// v2
bool has_path_sum(const TreeNode *root, int target_sum) {
    if (!root) return false;
    int rest = target_sum - root->val;
    if (!root->left && !root->right) return rest == 0;
    return has_path_sum(root->left, rest) || has_path_sum(root->right, rest);
}
//// sub
Two stacks run in parallel: one holds nodes, the other the sum from the root to this node. => Each entry of the stack holds a node and the sum from the root to this node.
//// test
static bool check_and_free(TreeNode *root, int target_sum) {
    bool found = has_path_sum(root, target_sum);
    tree_free(root);
    return found;
}

TEST(found) {
    CHECK(check_and_free(TREE(5, 4, 8, 11, NIL, 13, 4, 7, 2, NIL, NIL, NIL, 1), 22));
}

TEST(not_found) {
    CHECK(!check_and_free(TREE(1, 2, 3), 5));
}

TEST(empty) {
    CHECK(!has_path_sum(NULL, 0));
}
