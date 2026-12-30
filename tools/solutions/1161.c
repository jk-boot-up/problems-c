//// h
/* Returns the level with the largest sum, the highest one if there are several. The root is on level 1. */
int max_level_sum(const TreeNode *root);
//// v1
int max_level_sum(const TreeNode *root) {
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0, best = INT_MIN, best_level = 0;
    queue[tail++] = root;
    for (int level = 1; head < tail; level++) {
        int sum = 0;
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head];
            sum += n->val;
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
        if (sum > best) {
            best = sum;
            best_level = level;
        }
    }
    free(queue);
    return best_level;
}
//// v2
static void visit(const TreeNode *node, int depth, Vec *sums) {
    if (!node) return;
    if (depth == sums->len) vec_push(sums, 0);
    sums->data[depth] += node->val;
    visit(node->left, depth + 1, sums);
    visit(node->right, depth + 1, sums);
}

int max_level_sum(const TreeNode *root) {
    Vec sums = {0};
    visit(root, 0, &sums);
    int best = 0;
    for (int i = 1; i < sums.len; i++) {
        if (sums.data[i] > sums.data[best]) best = i;
    }
    vec_free(&sums);
    return best + 1;
}
//// sub
**O(w)** — the widest level. => **O(n)** — the queue array has room for all nodes; only the widest level waits at the same time.
//// test
static int level_and_free(TreeNode *root) {
    int result = max_level_sum(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(2, level_and_free(TREE(1, 7, 0, 7, -8, NIL, NIL)));
    CHECK_INT(2, level_and_free(TREE(989, NIL, 10250, 98693, -89388, NIL, NIL, NIL, -32127)));
}
