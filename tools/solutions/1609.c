//// h
/*
 * Counting levels from 0, even levels must hold odd values that rise from left to right, and odd levels even values that
 * fall. Returns whether this is so.
 */
bool is_even_odd_tree(const TreeNode *root);
//// v1
bool is_even_odd_tree(const TreeNode *root) {
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    bool valid = true, even = true;
    queue[tail++] = root;
    for (; head < tail && valid; even = !even) {
        long long before = even ? LLONG_MIN : LLONG_MAX;
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head];
            if (even && (n->val % 2 == 0 || n->val <= before)) valid = false;
            if (!even && (n->val % 2 == 1 || n->val >= before)) valid = false;
            before = n->val;
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
    }
    free(queue);
    return valid;
}
//// v2
/* last holds the latest value of each level. */
static bool fits(const TreeNode *node, int depth, Vec *last) {
    if (!node) return true;
    bool even = depth % 2 == 0;
    if (even == (node->val % 2 == 0)) return false;
    if (depth == last->len) {
        vec_push(last, node->val);
    } else {
        int before = last->data[depth];
        if (even ? node->val <= before : node->val >= before) return false;
        last->data[depth] = node->val;
    }
    return fits(node->left, depth + 1, last) && fits(node->right, depth + 1, last);
}

bool is_even_odd_tree(const TreeNode *root) {
    Vec last = {0};
    bool result = fits(root, 0, &last);
    vec_free(&last);
    return result;
}
//// sub
**O(w)** — the widest level. => **O(n)** — the queue array has room for all nodes; only the widest level waits at the same time.
//// test
static bool check_and_free(TreeNode *root) {
    bool result = is_even_odd_tree(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK(check_and_free(TREE(1, 10, 4, 3, NIL, 7, 9, 12, 8, 6, NIL, NIL, 2)));
    CHECK(!check_and_free(TREE(5, 4, 2, 3, 3, 7)));
    CHECK(!check_and_free(TREE(5, 9, 1, 3, 5, 7)));
    CHECK(check_and_free(TREE(1)));
    CHECK(check_and_free(TREE(11, 8, 6, 1, 3, 9, 11, 30, 20, 18, 16, 12, 10, 4, 2, 17)));
}
