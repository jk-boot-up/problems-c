//// h
/* Returns whether two different nodes of the search tree have the sum k. */
bool find_target(const TreeNode *root, int k);
//// v1
static bool visit(const TreeNode *node, const TreeNode *root, int k) {
    if (!node) return false;
    int wanted = k - node->val;
    const TreeNode *partner = root;
    while (partner && partner->val != wanted) partner = wanted < partner->val ? partner->left : partner->right;
    return (partner && partner != node) || visit(node->left, root, k) || visit(node->right, root, k);
}

bool find_target(const TreeNode *root, int k) {
    return visit(root, root, k);
}
//// v2
bool find_target(const TreeNode *root, int k) {
    HashMap seen = {0};
    const TreeNode **stack = xmalloc((size_t)tree_size(root) * sizeof *stack);
    int size = 0;
    bool found = false;
    stack[size++] = root;
    while (size > 0 && !found) {
        const TreeNode *n = stack[--size];
        found = map_has(&seen, k - n->val);
        map_add(&seen, n->val);
        if (n->left) stack[size++] = n->left;
        if (n->right) stack[size++] = n->right;
    }
    map_free(&seen);
    free(stack);
    return found;
}
//// test
static bool find_and_free(TreeNode *root, int k) {
    bool result = find_target(root, k);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK(find_and_free(TREE(5, 3, 6, 2, 4, NIL, 7), 9));
    CHECK(!find_and_free(TREE(5, 3, 6, 2, 4, NIL, 7), 28));
    CHECK(!find_and_free(TREE(1), 2));
}
