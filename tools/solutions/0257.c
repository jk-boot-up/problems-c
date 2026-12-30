//// h
/* Returns the values on the way from the root to each leaf, such as "1->2->5", from the left leaf to the right one. */
StrVec binary_tree_paths(const TreeNode *root);
//// v1
typedef struct {
    const TreeNode *node;
    char *text; /* the way to this node */
} Entry;

/* Returns the entry of a child: its way is the one of its parent and one more value. */
static Entry child_entry(const TreeNode *child, const char *before) {
    StrBuf text = {0};
    sb_str(&text, before);
    sb_str(&text, "->");
    sb_int(&text, child->val);
    return (Entry){child, sb_take(&text)};
}

StrVec binary_tree_paths(const TreeNode *root) {
    StrVec out = {0};
    Entry *stack = xmalloc((size_t)tree_size(root) * sizeof *stack);
    int size = 0;
    StrBuf first = {0};
    sb_int(&first, root->val);
    stack[size++] = (Entry){root, sb_take(&first)};
    while (size > 0) {
        Entry e = stack[--size];
        const TreeNode *left = e.node->left, *right = e.node->right;
        if (right) stack[size++] = child_entry(right, e.text);
        if (left) stack[size++] = child_entry(left, e.text);
        if (left || right) free(e.text);
        else strvec_push(&out, e.text);
    }
    free(stack);
    return out;
}
//// v2
static void dfs(const TreeNode *node, StrBuf *path, StrVec *out) {
    if (!node) return;
    int mark = path->len;
    if (mark > 0) sb_str(path, "->");
    sb_int(path, node->val);
    if (!node->left && !node->right) strvec_push(out, copy_mem(path->data, path->len));
    dfs(node->left, path, out);
    dfs(node->right, path, out);
    path->len = mark;
}

StrVec binary_tree_paths(const TreeNode *root) {
    StrVec out = {0};
    StrBuf path = {0};
    dfs(root, &path, &out);
    free(path.data);
    return out;
}
//// test
static StrVec paths(TreeNode *root) {
    StrVec result = binary_tree_paths(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_STRVEC("[1->2->5,1->3]", paths(TREE(1, 2, 3, NIL, 5)));
    CHECK_STRVEC("[1]", paths(TREE(1)));
    CHECK_STRVEC("[-1->-2]", paths(TREE(-1, -2)));
}
//// sub
the recursion and the builder. => the recursion and the buffer.
