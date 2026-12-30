//// h
/*
 * Returns the shortest way between the nodes with two values (all are different): 'U' goes to the parent, 'L' and 'R' to the
 * children. The caller frees the result.
 */
char *get_directions(const TreeNode *root, int start_value, int dest_value);
//// v1
/* Stores the parent of each node and returns the node with this value. */
static const TreeNode *link_parents(const TreeNode *node, const TreeNode *up, HashMap *parent, int value) {
    if (!node) return NULL;
    map_put(parent, (intptr_t)node, (intptr_t)up);
    const TreeNode *l = link_parents(node->left, node, parent, value), *r = link_parents(node->right, node, parent, value);
    return node->val == value ? node : l ? l : r;
}

char *get_directions(const TreeNode *root, int start_value, int dest_value) {
    HashMap parent = {0}, from = {0}; /* from: reached node -> the node before it */
    const TreeNode *start = link_parents(root, NULL, &parent, start_value);
    const TreeNode **queue = xmalloc((size_t)parent.size * sizeof *queue), *node;
    int head = 0, tail = 0;
    queue[tail++] = start;
    map_put(&from, (intptr_t)start, 0);
    while ((node = queue[head++])->val != dest_value) {
        const TreeNode *next[] = {node->left, node->right, (const TreeNode *)(intptr_t)map_get(&parent, (intptr_t)node, 0)};
        for (int i = 0; i < 3; i++) {
            if (!next[i] || map_has(&from, (intptr_t)next[i])) continue;
            map_put(&from, (intptr_t)next[i], (intptr_t)node);
            queue[tail++] = next[i];
        }
    }
    int length = 0;
    for (const TreeNode *n = node; n != start; n = (const TreeNode *)(intptr_t)map_get(&from, (intptr_t)n, 0)) length++;
    char *way = xmalloc((size_t)length + 1);
    way[length] = '\0';
    while (node != start) { /* backwards */
        const TreeNode *before = (const TreeNode *)(intptr_t)map_get(&from, (intptr_t)node, 0);
        way[--length] = before->left == node ? 'L' : before->right == node ? 'R' : 'U';
        node = before;
    }
    map_free(&parent);
    map_free(&from);
    free(queue);
    return way;
}
//// v2
/* Appends the way from node down to the value and returns true, or returns false. */
static bool find(const TreeNode *node, int value, StrBuf *path) {
    if (!node) return false;
    if (node->val == value) return true;
    sb_char(path, 'L');
    if (find(node->left, value, path)) return true;
    path->data[path->len - 1] = 'R';
    if (find(node->right, value, path)) return true;
    path->len--;
    return false;
}

char *get_directions(const TreeNode *root, int start_value, int dest_value) {
    StrBuf to_start = {0}, to_dest = {0};
    find(root, start_value, &to_start);
    find(root, dest_value, &to_dest);
    char *a = sb_take(&to_start), *b = sb_take(&to_dest);
    int common = 0;
    while (a[common] && a[common] == b[common]) common++;
    StrBuf way = {0};
    for (const char *c = a + common; *c; c++) sb_char(&way, 'U');
    sb_str(&way, b + common);
    free(a);
    free(b);
    return sb_take(&way);
}
//// sub
The search remembers for every reached node the previous one and the letter, and the way is read backwards. => The search remembers the previous node for every reached one, and the way is read backwards; each pair of neighbours gives a letter.
//// test
static char *solve(TreeNode *root, int start, int dest) {
    char *way = get_directions(root, start, dest);
    tree_free(root);
    return way;
}

TEST(examples) {
    CHECK_STR_FREE("UURL", solve(TREE(5, 1, 2, 3, NIL, 6, 4), 3, 6));
    CHECK_STR_FREE("L", solve(TREE(2, 1), 2, 1));
    CHECK_STR_FREE("U", solve(TREE(2, 1), 1, 2));
    CHECK_STR_FREE("UR", solve(TREE(1, 2, 3), 2, 3));
}
