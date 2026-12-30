//// h
/*
 * Returns one root for each kind of subtree that occurs more than once, and their number in *count. The caller frees the
 * array; the nodes still belong to the tree.
 */
const TreeNode **find_duplicate_subtrees(const TreeNode *root, int *count);
//// v1
typedef struct {
    StrMap seen; /* text of a subtree -> how often it occurs */
    const TreeNode **out;
    int size;
} State;

/* Returns the text of a subtree. The caller frees it. */
static char *text_of(const TreeNode *node, State *s) {
    if (!node) return copy_str("#");
    char *left = text_of(node->left, s), *right = text_of(node->right, s);
    StrBuf text = {0};
    sb_int(&text, node->val);
    sb_char(&text, '(');
    sb_str(&text, left);
    sb_char(&text, ',');
    sb_str(&text, right);
    sb_char(&text, ')');
    free(left);
    free(right);
    char *result = sb_take(&text);
    if (++*smap_at(&s->seen, result) == 2) s->out[s->size++] = node;
    return result;
}

const TreeNode **find_duplicate_subtrees(const TreeNode *root, int *count) {
    State s = {.out = xmalloc(((size_t)tree_size(root) + 1) * sizeof *s.out)};
    free(text_of(root, &s));
    smap_free(&s.seen);
    *count = s.size;
    return s.out;
}
//// v2
typedef struct {
    StrMap numbers; /* number of the left child, value and number of the right child -> number of this kind */
    HashMap seen;   /* number -> how often it occurs */
    const TreeNode **out;
    int size;
} State;

/* Returns the number of a subtree. */
static int number_of(const TreeNode *node, State *s) {
    if (!node) return 0;
    char key[40];
    int left = number_of(node->left, s), right = number_of(node->right, s);
    snprintf(key, sizeof key, "%d,%d,%d", left, node->val, right);
    long long *number = smap_at(&s->numbers, key);
    if (*number == 0) *number = s->numbers.map.size;
    if (++*map_at(&s->seen, *number) == 2) s->out[s->size++] = node;
    return (int)*number;
}

const TreeNode **find_duplicate_subtrees(const TreeNode *root, int *count) {
    State s = {.out = xmalloc(((size_t)tree_size(root) + 1) * sizeof *s.out)};
    number_of(root, &s);
    smap_free(&s.numbers);
    map_free(&s.seen);
    *count = s.size;
    return s.out;
}
//// test
static void write_tree(const TreeNode *node, StrBuf *out) {
    if (!node) {
        sb_char(out, '.');
        return;
    }
    sb_int(out, node->val);
    write_tree(node->left, out);
    write_tree(node->right, out);
}

/* Returns the found subtrees as texts (value, left, right; a dot for no child) and frees the tree. */
static StrVec solve(TreeNode *root) {
    int count;
    const TreeNode **found = find_duplicate_subtrees(root, &count);
    StrVec texts = {0};
    for (int i = 0; i < count; i++) {
        StrBuf text = {0};
        write_tree(found[i], &text);
        strvec_push(&texts, sb_take(&text));
    }
    free(found);
    tree_free(root);
    return texts;
}

TEST(examples) {
    CHECK_STRVEC_ANY("[24...,4..]", solve(TREE(1, 2, 3, 4, NIL, 2, 4, NIL, NIL, 4)));
    CHECK_STRVEC_ANY("[1..]", solve(TREE(2, 1, 1)));
    CHECK_STRVEC_ANY("[23...,3..]", solve(TREE(2, 2, 2, 3, NIL, 3, NIL)));
    CHECK_STRVEC_ANY("[]", solve(TREE(1, 2, 3)));
}
