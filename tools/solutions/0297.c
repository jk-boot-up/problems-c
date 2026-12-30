//// h
/* Writes the tree as text. The caller frees it. */
char *serialize(const TreeNode *root);
/* Builds the tree that serialize wrote as data. The caller frees it. */
TreeNode *deserialize(const char *data);
//// v1
char *serialize(const TreeNode *root) {
    StrBuf out = {0};
    const TreeNode **stack = xmalloc((size_t)(tree_size(root) + 1) * sizeof *stack);
    int size = 0;
    stack[size++] = root;
    while (size > 0) {
        const TreeNode *node = stack[--size];
        if (out.len > 0) sb_char(&out, ',');
        if (!node) {
            sb_char(&out, '#');
            continue;
        }
        sb_int(&out, node->val);
        stack[size++] = node->right;
        stack[size++] = node->left;
    }
    free(stack);
    return sb_take(&out);
}

/* Reads one value and moves data to the next one; '#' gives NULL. */
static TreeNode *next_node(const char **data) {
    char *end = (char *)*data + 1;
    TreeNode *node = **data == '#' ? NULL : tree_node((int)strtol(*data, &end, 10), NULL, NULL);
    *data = *end == ',' ? end + 1 : end;
    return node;
}

TreeNode *deserialize(const char *data) {
    TreeNode **open = xmalloc((strlen(data) + 1) * sizeof *open); /* nodes without a right child yet */
    int size = 0;
    TreeNode *root = next_node(&data);
    if (root) open[size++] = root;
    bool left = true;
    while (*data) {
        TreeNode *node = next_node(&data);
        if (left) open[size - 1]->left = node;
        else open[--size]->right = node;
        if (node) open[size++] = node;
        left = node != NULL;
    }
    free(open);
    return root;
}
//// v2
static void write(const TreeNode *n, StrBuf *out) {
    if (out->len > 0) sb_char(out, ',');
    if (!n) {
        sb_char(out, '#');
        return;
    }
    sb_int(out, n->val);
    write(n->left, out);
    write(n->right, out);
}

char *serialize(const TreeNode *root) {
    StrBuf out = {0};
    write(root, &out);
    return sb_take(&out);
}

/* Reads one tree and moves data behind it. */
static TreeNode *build(const char **data) {
    if (**data == ',') ++*data;
    if (**data == '#') {
        ++*data;
        return NULL;
    }
    char *end;
    TreeNode *n = tree_node((int)strtol(*data, &end, 10), NULL, NULL);
    *data = end;
    n->left = build(data);
    n->right = build(data);
    return n;
}

TreeNode *deserialize(const char *data) {
    return build(&data);
}
//// sub
An explicit stack avoids deep recursion. => Both functions are recursive, so a very deep tree needs a deep call stack.
the string and the stack. => the string and the call stack.
//// test
TEST(round_trip) {
    TreeNode *root = TREE(1, 2, 3, NIL, NIL, 4, 5);
    char *s = serialize(root);
    CHECK_STR("1,2,#,#,3,4,#,#,5,#,#", s);
    CHECK_TREE("[1,2,3,null,null,4,5]", deserialize(s));
    free(s);
    tree_free(root);
}

TEST(empty) {
    char *s = serialize(NULL);
    CHECK(deserialize(s) == NULL);
    free(s);
}

TEST(negatives) {
    TreeNode *root = TREE(-1, NIL, -2, -3);
    char *s = serialize(root);
    CHECK_TREE("[-1,null,-2,-3]", deserialize(s));
    free(s);
    tree_free(root);
}
