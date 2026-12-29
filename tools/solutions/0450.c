//// h
/* Removes the node with the value key, if there is one, from the search tree, frees it and returns the root. */
TreeNode *delete_node(TreeNode *root, int key);
//// v1
static void collect(const TreeNode *node, int key, Vec *values) {
    if (!node) return;
    collect(node->left, key, values);
    if (node->val != key) vec_push(values, node->val);
    collect(node->right, key, values);
}

static TreeNode *build(const int *values, int from, int end) {
    if (from == end) return NULL;
    int middle = from + (end - from) / 2;
    return tree_node(values[middle], build(values, from, middle), build(values, middle + 1, end));
}

TreeNode *delete_node(TreeNode *root, int key) {
    Vec values = {0};
    collect(root, key, &values);
    tree_free(root);
    TreeNode *rebuilt = build(values.data, 0, values.len);
    vec_free(&values);
    return rebuilt;
}
//// v2
TreeNode *delete_node(TreeNode *root, int key) {
    if (!root) return NULL;
    if (key < root->val) {
        root->left = delete_node(root->left, key);
    } else if (key > root->val) {
        root->right = delete_node(root->right, key);
    } else if (!root->left || !root->right) {
        TreeNode *child = root->left ? root->left : root->right;
        free(root);
        return child;
    } else {
        const TreeNode *succ = root->right;
        while (succ->left) succ = succ->left;
        root->val = succ->val;
        root->right = delete_node(root->right, succ->val);
    }
    return root;
}
//// test
static void inorder(const TreeNode *n, Vec *out) {
    if (!n) return;
    inorder(n->left, out);
    vec_push(out, n->val);
    inorder(n->right, out);
}

static Vec after_delete(int key) {
    TreeNode *root = delete_node(TREE(5, 3, 6, 2, 4, NIL, 7), key);
    Vec out = {0};
    inorder(root, &out);
    tree_free(root);
    return out;
}

TEST(two_children) {
    CHECK_VEC("[2,4,5,6,7]", after_delete(3));
}

TEST(leaf_root_and_missing) {
    CHECK_VEC("[2,3,4,5,6]", after_delete(7));
    CHECK_VEC("[2,3,4,6,7]", after_delete(5));
    CHECK_VEC("[2,3,4,5,6,7]", after_delete(0));
}
