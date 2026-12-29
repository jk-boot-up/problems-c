//// h
/*
 * Each description {parent, child, is_left} is one edge of a binary tree with different values. Returns the tree; the caller
 * frees it.
 */
TreeNode *create_binary_tree(int (*descriptions)[3], int n);
//// v1
static TreeNode *build(int (*descriptions)[3], int n, int value) {
    TreeNode *node = tree_node(value, NULL, NULL);
    for (int i = 0; i < n; i++) {
        if (descriptions[i][0] != value) continue;
        TreeNode *child = build(descriptions, n, descriptions[i][1]);
        if (descriptions[i][2] == 1) node->left = child;
        else node->right = child;
    }
    return node;
}

TreeNode *create_binary_tree(int (*descriptions)[3], int n) {
    int root = descriptions[0][0];
    for (bool moved = true; moved;) { /* go up to the root */
        moved = false;
        for (int i = 0; i < n; i++) {
            if (descriptions[i][1] != root) continue;
            root = descriptions[i][0];
            moved = true;
        }
    }
    return build(descriptions, n, root);
}
//// v2
static TreeNode *node_of(HashMap *nodes, int value) {
    long long *node = map_at(nodes, value);
    if (!*node) *node = (intptr_t)tree_node(value, NULL, NULL);
    return (TreeNode *)(intptr_t)*node;
}

TreeNode *create_binary_tree(int (*descriptions)[3], int n) {
    HashMap nodes = {0}, children = {0}; /* value -> pointer to its node; the values of all children */
    for (int i = 0; i < n; i++) {
        TreeNode *parent = node_of(&nodes, descriptions[i][0]), *child = node_of(&nodes, descriptions[i][1]);
        if (descriptions[i][2] == 1) parent->left = child;
        else parent->right = child;
        map_add(&children, descriptions[i][1]);
    }
    int i = 0;
    while (map_has(&children, descriptions[i][0])) i++;
    TreeNode *root = node_of(&nodes, descriptions[i][0]);
    map_free(&nodes);
    map_free(&children);
    return root;
}
//// test
TEST(examples) {
    CHECK_TREE("[50,20,80,15,17,19]",
               create_binary_tree(ROWS(3, {20, 15, 1}, {20, 17, 0}, {50, 20, 1}, {50, 80, 0}, {80, 19, 1})));
    CHECK_TREE("[1,2,null,null,3,4]", create_binary_tree(ROWS(3, {1, 2, 1}, {2, 3, 0}, {3, 4, 1})));
}
