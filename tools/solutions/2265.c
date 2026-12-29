//// h
/* Returns how many nodes have the value of the average, rounded down, of all values in their subtree. */
int average_of_subtree(const TreeNode *root);
//// v1
static int sum(const TreeNode *t) { return t ? t->val + sum(t->left) + sum(t->right) : 0; }

static int size(const TreeNode *t) { return t ? 1 + size(t->left) + size(t->right) : 0; }

int average_of_subtree(const TreeNode *root) {
    if (!root) return 0;
    int own = root->val == sum(root) / size(root);
    return own + average_of_subtree(root->left) + average_of_subtree(root->right);
}
//// v2
typedef struct {
    int sum, size;
} Subtree;

static Subtree measure(const TreeNode *t, int *count) {
    if (!t) return (Subtree){0, 0};
    Subtree l = measure(t->left, count), r = measure(t->right, count);
    Subtree all = {l.sum + r.sum + t->val, l.size + r.size + 1};
    *count += t->val == all.sum / all.size;
    return all;
}

int average_of_subtree(const TreeNode *root) {
    int count = 0;
    measure(root, &count);
    return count;
}
//// test
static void check(int expected, TreeNode *root) {
    CHECK_INT(expected, average_of_subtree(root));
    tree_free(root);
}

TEST(examples) {
    check(5, TREE(4, 8, 5, 0, 1, NIL, 6));
    check(1, TREE(1));
    check(1, TREE(1, NIL, 3, NIL, 9));
}
