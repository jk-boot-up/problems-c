//// h
/*
 * Removes the nodes with the count values in to_delete from a tree with different values and releases them. Writes the roots
 * of the remaining trees to roots, which has room for one per node, and returns their number. The caller frees the trees.
 */
int del_nodes(TreeNode *root, const int *to_delete, int count, TreeNode **roots);
//// v1
typedef struct {
    HashMap deleted;
    TreeNode **roots;
    int size;
} State;

/* Returns the node, or NULL if it was deleted. */
static TreeNode *walk(TreeNode *node, bool parent_gone, State *state) {
    if (!node) return NULL;
    bool gone = map_has(&state->deleted, node->val);
    if (parent_gone && !gone) state->roots[state->size++] = node;
    node->left = walk(node->left, gone, state);
    node->right = walk(node->right, gone, state);
    if (!gone) return node;
    free(node);
    return NULL;
}

int del_nodes(TreeNode *root, const int *to_delete, int count, TreeNode **roots) {
    State state = {.roots = roots};
    for (int i = 0; i < count; i++) map_add(&state.deleted, to_delete[i]);
    walk(root, true, &state);
    map_free(&state.deleted);
    return state.size;
}
//// v2
int del_nodes(TreeNode *root, const int *to_delete, int count, TreeNode **roots) {
    HashMap deleted = {0};
    TreeNode **queue = xmalloc((size_t)tree_size(root) * sizeof *queue);
    int size = 0, head = 0, tail = 0;
    for (int i = 0; i < count; i++) map_add(&deleted, to_delete[i]);
    if (!map_has(&deleted, root->val)) roots[size++] = root;
    queue[tail++] = root;
    while (head < tail) {
        TreeNode *node = queue[head++], **links[] = {&node->left, &node->right};
        bool gone = map_has(&deleted, node->val);
        for (int i = 0; i < 2; i++) {
            TreeNode *child = *links[i];
            if (!child) continue;
            queue[tail++] = child;
            if (map_has(&deleted, child->val)) *links[i] = NULL;
            else if (gone) roots[size++] = child;
        }
        if (gone) free(node);
    }
    free(queue);
    map_free(&deleted);
    return size;
}
//// sub
and return `NULL` for a deleted node so its parent => release a deleted node and return `NULL` for it so its parent
//// test
/* Checks and releases the tree with this root value. */
static void check_root(TreeNode **roots, int size, int val, const char *expected) {
    for (int i = 0; i < size; i++) {
        if (!roots[i] || roots[i]->val != val) continue;
        CHECK_TREE(expected, roots[i]);
        roots[i] = NULL;
        return;
    }
    CHECK(!"root found");
}

TEST(examples) {
    TreeNode *roots[7];
    CHECK_INT(3, del_nodes(TREE(1, 2, 3, 4, 5, 6, 7), INTS(3, 5), roots));
    check_root(roots, 3, 1, "[1,2,null,4]");
    check_root(roots, 3, 6, "[6]");
    check_root(roots, 3, 7, "[7]");
    CHECK_INT(1, del_nodes(TREE(1, 2, 4, NIL, 3), INTS(3), roots));
    check_root(roots, 1, 1, "[1,2,4]");
    CHECK_INT(2, del_nodes(TREE(1, 2, 3), INTS(1), roots));
    check_root(roots, 2, 2, "[2]");
    check_root(roots, 2, 3, "[3]");
}
