//// h
/*
 * Builds a tree with these two orders of its n different values, which are from 1 to n. If several trees fit, any of them is
 * fine. The caller frees the tree.
 */
TreeNode *construct_from_pre_post(const int *preorder, const int *postorder, int n);
//// v1
TreeNode *construct_from_pre_post(const int *preorder, const int *postorder, int n) {
    if (n == 0) return NULL;
    TreeNode *root = tree_node(preorder[0], NULL, NULL);
    if (n == 1) return root;
    int left = 1; /* size of the left subtree */
    while (postorder[left - 1] != preorder[1]) left++;
    root->left = construct_from_pre_post(preorder + 1, postorder, left);
    root->right = construct_from_pre_post(preorder + 1 + left, postorder + left, n - 1 - left);
    return root;
}
//// v2
/* Builds the subtree of this size whose values begin at the indices pre and post; place: index in the postorder. */
static TreeNode *build(const int *preorder, const int *place, int pre, int post, int size) {
    if (size == 0) return NULL;
    TreeNode *root = tree_node(preorder[pre], NULL, NULL);
    if (size == 1) return root;
    int left = place[preorder[pre + 1]] - post + 1;
    root->left = build(preorder, place, pre + 1, post, left);
    root->right = build(preorder, place, pre + 1 + left, post + left, size - 1 - left);
    return root;
}

TreeNode *construct_from_pre_post(const int *preorder, const int *postorder, int n) {
    int *place = xmalloc(((size_t)n + 1) * sizeof *place);
    for (int i = 0; i < n; i++) place[postorder[i]] = i;
    TreeNode *root = build(preorder, place, 0, 0, n);
    free(place);
    return root;
}
//// sub
**Copies of the ranges.** The same rule with `Arrays.copyOfRange` and a linear search. This is easier to read, but each level copies its values. => **Parts of the arrays.** The same rule with pointers into both arrays and a linear search. This is easier to read, but each level searches again.
* Time: **O(n²)** — search and copies in every call, if the tree is a chain. => * Time: **O(n²)** — one search in every call, if the tree is a chain.
* Space: **O(n²)** — the copied arrays of all open calls, if the tree is a chain. => * Space: **O(n)** — recursion depth, if the tree is a chain.
//// test
static void orders(const TreeNode *t, Vec *pre, Vec *post) {
    if (!t) return;
    vec_push(pre, t->val);
    orders(t->left, pre, post);
    orders(t->right, pre, post);
    vec_push(post, t->val);
}

static void check(const int *pre, const int *post, int n) {
    TreeNode *root = construct_from_pre_post(pre, post, n);
    Vec a = {0}, b = {0};
    orders(root, &a, &b);
    CHECK_INT(n, a.len);
    CHECK(memcmp(pre, a.data, (size_t)n * sizeof *pre) == 0);
    CHECK(memcmp(post, b.data, (size_t)n * sizeof *post) == 0);
    vec_free(&a);
    vec_free(&b);
    tree_free(root);
}

TEST(examples) {
    check((int[]){1, 2, 4, 5, 3, 6, 7}, INTS(4, 5, 2, 6, 7, 3, 1));
    check((int[]){1}, INTS(1));
    check((int[]){2, 1, 3}, INTS(3, 1, 2));
    check((int[]){1, 2, 3, 4, 5}, INTS(3, 4, 2, 5, 1));
}
