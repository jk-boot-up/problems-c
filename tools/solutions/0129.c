//// h
/* Every path from the root to a leaf spells a number, digit by digit. Returns the sum of these numbers. */
int sum_numbers(const TreeNode *root);
//// v1
static void collect(const TreeNode *node, const char *before, StrVec *numbers) {
    if (!node) return;
    StrBuf text = {0};
    sb_str(&text, before);
    sb_int(&text, node->val);
    if (!node->left && !node->right) strvec_push(numbers, copy_str(text.data));
    collect(node->left, text.data, numbers);
    collect(node->right, text.data, numbers);
    free(text.data);
}

int sum_numbers(const TreeNode *root) {
    StrVec numbers = {0};
    collect(root, "", &numbers);
    int sum = 0;
    for (int i = 0; i < numbers.len; i++) sum += atoi(numbers.data[i]);
    strvec_free(&numbers);
    return sum;
}
//// v2
static int dfs(const TreeNode *n, int prefix) {
    if (!n) return 0;
    int value = prefix * 10 + n->val;
    if (!n->left && !n->right) return value;
    return dfs(n->left, value) + dfs(n->right, value);
}

int sum_numbers(const TreeNode *root) {
    return dfs(root, 0);
}
//// test
static int sum_and_free(TreeNode *root) {
    int sum = sum_numbers(root);
    tree_free(root);
    return sum;
}

TEST(small) {
    CHECK_INT(25, sum_and_free(TREE(1, 2, 3)));
}

TEST(example2) {
    CHECK_INT(1026, sum_and_free(TREE(4, 9, 0, 5, 1)));
}

TEST(single) {
    CHECK_INT(7, sum_and_free(TREE(7)));
}
