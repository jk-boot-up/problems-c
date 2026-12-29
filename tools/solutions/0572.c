//// h
/* Returns whether some node of root and everything below it equals sub_root. */
bool is_subtree(const TreeNode *root, const TreeNode *sub_root);
//// v1
static bool same(const TreeNode *a, const TreeNode *b) {
    if (!a || !b) return a == b;
    return a->val == b->val && same(a->left, b->left) && same(a->right, b->right);
}

bool is_subtree(const TreeNode *root, const TreeNode *sub_root) {
    if (!root) return false;
    return same(root, sub_root) || is_subtree(root->left, sub_root) || is_subtree(root->right, sub_root);
}
//// v2
/* Writes a comma and the value of each node in preorder, and ",#" for an empty place. */
static void write(const TreeNode *n, StrBuf *text) {
    sb_char(text, ',');
    if (!n) {
        sb_char(text, '#');
        return;
    }
    sb_int(text, n->val);
    write(n->left, text);
    write(n->right, text);
}

bool is_subtree(const TreeNode *root, const TreeNode *sub_root) {
    StrBuf text = {0}, part = {0};
    write(root, &text);
    write(sub_root, &part);
    bool found = strstr(text.data, part.data) != NULL;
    free(text.data);
    free(part.data);
    return found;
}
//// sub
The library search is fast in practice; => The library search `strstr` is fast in practice;
//// test
TEST(examples) {
    TreeNode *a = TREE(3, 4, 5, 1, 2), *b = TREE(3, 4, 5, 1, 2, NIL, NIL, NIL, NIL, 0), *sub = TREE(4, 1, 2);
    CHECK(is_subtree(a, sub));
    CHECK(!is_subtree(b, sub));
    tree_free(a);
    tree_free(b);
    tree_free(sub);
}
