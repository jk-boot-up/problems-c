//// h
/*
 * traversal lists the values of a tree in preorder, each after as many dashes as its depth; an only child is a left one.
 * Returns the tree, which the caller frees.
 */
TreeNode *recover_from_preorder(const char *traversal);
//// v1
/* Reads the subtree at *at if its root has this depth; *at moves behind it. */
static TreeNode *read_tree(const char **at, int depth) {
    int dashes = (int)strspn(*at, "-");
    if (dashes != depth || !**at) return NULL;
    *at += dashes;
    int value = 0;
    while (isdigit((unsigned char)**at)) value = 10 * value + *(*at)++ - '0';
    TreeNode *node = tree_node(value, NULL, NULL);
    node->left = read_tree(at, depth + 1);
    node->right = read_tree(at, depth + 1);
    return node;
}

TreeNode *recover_from_preorder(const char *traversal) { return read_tree(&traversal, 0); }
//// v2
TreeNode *recover_from_preorder(const char *traversal) {
    TreeNode **path = xmalloc((strlen(traversal) + 1) * sizeof *path); /* path[d]: the current node at depth d */
    path[0] = NULL;
    while (*traversal) {
        int depth = 0, value = 0;
        for (; *traversal == '-'; traversal++) depth++;
        for (; isdigit((unsigned char)*traversal); traversal++) value = 10 * value + *traversal - '0';
        TreeNode *node = tree_node(value, NULL, NULL);
        path[depth] = node;
        if (depth == 0) continue;
        TreeNode *parent = path[depth - 1];
        if (parent->left) parent->right = node;
        else parent->left = node;
    }
    TreeNode *root = path[0];
    free(path);
    return root;
}
//// test
TEST(examples) {
    CHECK_TREE("[1,2,5,3,4,6,7]", recover_from_preorder("1-2--3--4-5--6--7"));
    CHECK_TREE("[1,2,5,3,null,6,null,4,null,7]", recover_from_preorder("1-2--3---4-5--6---7"));
    CHECK_TREE("[1,401,null,349,88,90]", recover_from_preorder("1-401--349---90--88"));
    CHECK_TREE("[9]", recover_from_preorder("9"));
}
