//// h
/* Returns the values of each level from left to right, the lowest level first. */
Vec2 level_order_bottom(const TreeNode *root);
//// v1
Vec2 level_order_bottom(const TreeNode *root) {
    Vec2 out = {0};
    if (!root) return out;
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    queue[tail++] = root;
    while (head < tail) {
        Vec level = {0};
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head];
            vec_push(&level, n->val);
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
        vec2_push(&out, level); /* makes room for one more level */
        memmove(out.data + 1, out.data, (size_t)(out.len - 1) * sizeof *out.data);
        out.data[0] = level;
    }
    free(queue);
    return out;
}
//// v2
static void visit(const TreeNode *node, int depth, Vec2 *levels) {
    if (!node) return;
    if (depth == levels->len) vec2_push(levels, (Vec){0});
    vec_push(&levels->data[depth], node->val);
    visit(node->left, depth + 1, levels);
    visit(node->right, depth + 1, levels);
}

Vec2 level_order_bottom(const TreeNode *root) {
    Vec2 levels = {0};
    visit(root, 0, &levels);
    for (int l = 0, r = levels.len - 1; l < r; l++, r--) {
        Vec t = levels.data[l];
        levels.data[l] = levels.data[r];
        levels.data[r] = t;
    }
    return levels;
}
//// sub
**O(w)** — the widest level. => **O(n)** — the queue array has room for all nodes; only the widest level waits at the same time.
**BFS + addFirst.** Collect each level as usual and insert it at the front of a `LinkedList`. => **BFS + insert in front.** Collect each level as usual and insert it at the front of the result. `memmove` shifts the levels that are already there by one place; only a pointer and two sizes move per level, not the values.
**O(n)** — each node once. => **O(n)** — each node once; with `L` levels, about `L² / 2` short entries are shifted, too, which matters only for very deep trees.
//// test
static Vec2 levels_and_free(TreeNode *root) {
    Vec2 result = level_order_bottom(root);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_VEC2("[[15,7],[9,20],[3]]", levels_and_free(TREE(3, 9, 20, NIL, NIL, 15, 7)));
    CHECK_VEC2("[]", levels_and_free(NULL));
    CHECK_VEC2("[[1]]", levels_and_free(TREE(1)));
}
