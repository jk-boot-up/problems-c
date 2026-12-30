//// h
/* Returns the number of nodes that have no larger value above them. */
int good_nodes(const TreeNode *root);
//// v1
static int count(const TreeNode *node, Vec *way) {
    if (!node) return 0;
    int good = 1;
    for (int i = 0; i < way->len; i++) {
        if (way->data[i] > node->val) good = 0;
    }
    vec_push(way, node->val);
    good += count(node->left, way) + count(node->right, way);
    vec_pop(way);
    return good;
}

int good_nodes(const TreeNode *root) {
    Vec way = {0}; /* the values from the root to the current node */
    int good = count(root, &way);
    vec_free(&way);
    return good;
}
//// v2
static int dfs(const TreeNode *n, int max_so_far) {
    if (!n) return 0;
    int good = n->val >= max_so_far, m = imax(max_so_far, n->val);
    return good + dfs(n->left, m) + dfs(n->right, m);
}

int good_nodes(const TreeNode *root) {
    return dfs(root, INT_MIN);
}
//// v3
typedef struct {
    const TreeNode *node;
    int largest; /* largest value above the node */
} Entry;

int good_nodes(const TreeNode *root) {
    Entry *stack = xmalloc((size_t)tree_size(root) * sizeof *stack);
    int size = 0, good = 0;
    stack[size++] = (Entry){root, root->val};
    while (size > 0) {
        Entry e = stack[--size];
        if (e.node->val >= e.largest) good++;
        int largest = imax(e.largest, e.node->val);
        if (e.node->right) stack[size++] = (Entry){e.node->right, largest};
        if (e.node->left) stack[size++] = (Entry){e.node->left, largest};
    }
    free(stack);
    return good;
}
//// sub
at most one waiting node per level, up to `n`. => at most one waiting node per level, up to `n`; for simplicity the array has room for all nodes.
//// test
static int count_and_free(TreeNode *root) {
    int result = good_nodes(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(4, count_and_free(TREE(3, 1, 4, 3, NIL, 1, 5)));
    CHECK_INT(3, count_and_free(TREE(3, 3, NIL, 4, 2)));
    CHECK_INT(1, count_and_free(TREE(1)));
}
