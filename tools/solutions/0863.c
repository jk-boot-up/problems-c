//// h
/* Returns the values of all nodes that are k steps away from target, a node of the tree, in any order. */
Vec distance_k(const TreeNode *root, const TreeNode *target, int k);
//// v1
/* Adds the values of all nodes this deep below the node. */
static void collect(const TreeNode *node, int depth, Vec *found) {
    if (!node || depth < 0) return;
    if (depth == 0) vec_push(found, node->val);
    collect(node->left, depth - 1, found);
    collect(node->right, depth - 1, found);
}

/* Returns the distance from this node down to the target, or -1. */
static int search(const TreeNode *node, const TreeNode *target, int k, Vec *found) {
    if (!node) return -1;
    if (node == target) {
        collect(node, k, found);
        return 0;
    }
    int left = search(node->left, target, k, found);
    int right = left >= 0 ? -1 : search(node->right, target, k, found);
    if (left < 0 && right < 0) return -1;
    int distance = imax(left, right) + 1;
    if (distance == k) vec_push(found, node->val);
    else collect(left >= 0 ? node->right : node->left, k - distance - 1, found);
    return distance;
}

Vec distance_k(const TreeNode *root, const TreeNode *target, int k) {
    Vec found = {0};
    search(root, target, k, &found);
    return found;
}
//// v2
static void store_parents(const TreeNode *node, const TreeNode *above, HashMap *parent) {
    if (!node) return;
    map_put(parent, (intptr_t)node, (intptr_t)above);
    store_parents(node->left, node, parent);
    store_parents(node->right, node, parent);
}

Vec distance_k(const TreeNode *root, const TreeNode *target, int k) {
    HashMap parent = {0}, seen = {0};
    store_parents(root, NULL, &parent);
    const TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int head = 0, tail = 0;
    queue[tail++] = target;
    map_add(&seen, (intptr_t)target);
    for (int d = 0; d < k && head < tail; d++) {
        for (int level_end = tail; head < level_end; head++) {
            const TreeNode *n = queue[head], *above = (const TreeNode *)(intptr_t)map_get(&parent, (intptr_t)n, 0);
            const TreeNode *next[] = {n->left, n->right, above};
            for (int i = 0; i < 3; i++) {
                if (next[i] && map_add(&seen, (intptr_t)next[i])) queue[tail++] = next[i];
            }
        }
    }
    Vec out = {0};
    for (; head < tail; head++) vec_push(&out, queue[head]->val);
    free(queue);
    map_free(&parent);
    map_free(&seen);
    return out;
}
//// test
static Vec run(TreeNode *root, int target, int k) {
    Vec out = distance_k(root, tree_find(root, target), k);
    sort_ints(out.data, out.len);
    return out;
}

TEST(examples) {
    TreeNode *root = TREE(3, 5, 1, 6, 2, 0, 8, NIL, NIL, 7, 4), *single = TREE(1);
    CHECK_VEC("[1,4,7]", run(root, 5, 2));
    CHECK_VEC("[5]", run(root, 5, 0));
    CHECK_VEC("[0,2,6,8]", run(root, 3, 2));
    CHECK_VEC("[]", run(single, 1, 3));
    CHECK_VEC("[1]", run(root, 7, 4));
    tree_free(root);
    tree_free(single);
}
