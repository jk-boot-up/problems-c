//// h
/* Returns the values on every path from the root to a leaf that adds up to target_sum. The caller frees them. */
Vec2 path_sum(const TreeNode *root, int target_sum);
//// v1
typedef struct {
    const TreeNode *node;
    int left;   /* what is still missing after this node */
    Vec values; /* from the root to this node */
} Way;

static Way extend(const TreeNode *node, int left, const Vec *before) {
    Way way = {node, left - node->val, vec_copy(before->data, before->len)};
    vec_push(&way.values, node->val);
    return way;
}

Vec2 path_sum(const TreeNode *root, int target_sum) {
    Vec2 out = {0};
    if (!root) return out;
    Way *queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    queue[tail++] = extend(root, target_sum, &(Vec){0});
    while (head < tail) {
        Way way = queue[head++];
        const TreeNode *node = way.node;
        if (node->left) queue[tail++] = extend(node->left, way.left, &way.values);
        if (node->right) queue[tail++] = extend(node->right, way.left, &way.values);
        if (!node->left && !node->right && way.left == 0) vec2_push(&out, way.values);
        else vec_free(&way.values);
    }
    free(queue);
    return out;
}
//// v2
static void dfs(const TreeNode *n, int remaining, Vec *path, Vec2 *out) {
    if (!n) return;
    vec_push(path, n->val);
    remaining -= n->val;
    if (!n->left && !n->right && remaining == 0) vec2_push(out, vec_copy(path->data, path->len));
    dfs(n->left, remaining, path, out);
    dfs(n->right, remaining, path, out);
    vec_pop(path);
}

Vec2 path_sum(const TreeNode *root, int target_sum) {
    Vec2 out = {0};
    Vec path = {0};
    dfs(root, target_sum, &path, &out);
    vec_free(&path);
    return out;
}
//// test
TEST(example) {
    TreeNode *root = TREE(5, 4, 8, 11, NIL, 13, 4, 7, 2, NIL, NIL, 5, 1);
    CHECK_VEC2("[[5,4,11,2],[5,8,4,5]]", path_sum(root, 22));
    tree_free(root);
}

TEST(none) {
    TreeNode *root = TREE(1, 2, 3);
    CHECK_VEC2("[]", path_sum(root, 5));
    tree_free(root);
}
