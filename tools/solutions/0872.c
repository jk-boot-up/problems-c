//// h
/* Returns whether both trees have the same values in their leaves, read from left to right. */
bool leaf_similar(const TreeNode *root1, const TreeNode *root2);
//// v1
static void leaves(const TreeNode *n, Vec *out) {
    if (!n) return;
    if (!n->left && !n->right) vec_push(out, n->val);
    leaves(n->left, out);
    leaves(n->right, out);
}

bool leaf_similar(const TreeNode *root1, const TreeNode *root2) {
    Vec a = {0}, b = {0};
    leaves(root1, &a);
    leaves(root2, &b);
    bool same = a.len == b.len && memcmp(a.data, b.data, (size_t)a.len * sizeof *a.data) == 0;
    vec_free(&a);
    vec_free(&b);
    return same;
}
//// v2
typedef struct {
    const TreeNode **nodes;
    int size;
} Stack;

static Stack start(const TreeNode *root) {
    Stack s = {xmalloc((size_t)tree_size(root) * sizeof *s.nodes), 1};
    s.nodes[0] = root;
    return s;
}

static int next_leaf(Stack *s) {
    while (true) {
        const TreeNode *node = s->nodes[--s->size];
        if (!node->left && !node->right) return node->val;
        if (node->right) s->nodes[s->size++] = node->right;
        if (node->left) s->nodes[s->size++] = node->left;
    }
}

bool leaf_similar(const TreeNode *root1, const TreeNode *root2) {
    Stack a = start(root1), b = start(root2);
    bool same = true;
    while (same && a.size > 0 && b.size > 0) same = next_leaf(&a) == next_leaf(&b);
    same = same && a.size == 0 && b.size == 0;
    free(a.nodes);
    free(b.nodes);
    return same;
}
//// test
static bool compare(TreeNode *a, TreeNode *b) {
    bool result = leaf_similar(a, b);
    tree_free(a);
    tree_free(b);
    return result;
}

TEST(examples) {
    CHECK(compare(TREE(3, 5, 1, 6, 2, 9, 8, NIL, NIL, 7, 4),
                  TREE(3, 5, 1, 6, 7, 4, 2, NIL, NIL, NIL, NIL, NIL, NIL, 9, 8)));
    CHECK(!compare(TREE(1, 2, 3), TREE(1, 3, 2)));
}
