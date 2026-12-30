//// h
/*
 * An infection starts at the node with the value start (all values are different) and spreads to parents and children, one
 * edge per minute. Returns the minutes until the whole tree is infected.
 */
int amount_of_time(const TreeNode *root, int start);
//// v1
/* Numbers the nodes in preorder and stores the neighbours of each one. */
static void build(const TreeNode *node, int parent, HashMap *number_of, Vec2 *graph) {
    if (!node) return;
    int number = graph->len;
    map_put(number_of, node->val, number);
    vec2_push(graph, (Vec){0});
    if (parent >= 0) {
        vec_push(&graph->data[number], parent);
        vec_push(&graph->data[parent], number);
    }
    build(node->left, number, number_of, graph);
    build(node->right, number, number_of, graph);
}

int amount_of_time(const TreeNode *root, int start) {
    HashMap number_of = {0}; /* value -> number of its node */
    Vec2 graph = {0};
    build(root, -1, &number_of, &graph);
    bool *sick = xcalloc((size_t)graph.len, sizeof *sick);
    int *queue = xmalloc((size_t)graph.len * sizeof *queue), head = 0, tail = 0, minutes = -1;
    queue[tail++] = (int)map_get(&number_of, start, 0);
    sick[queue[0]] = true;
    while (head < tail) {
        minutes++;
        for (int level_end = tail; head < level_end; head++) {
            const Vec *next = &graph.data[queue[head]];
            for (int i = 0; i < next->len; i++) {
                if (sick[next->data[i]]) continue;
                sick[next->data[i]] = true;
                queue[tail++] = next->data[i];
            }
        }
    }
    map_free(&number_of);
    vec2_free(&graph);
    free(sick);
    free(queue);
    return minutes;
}
//// v2
/* Returns the depth of a subtree without the start node, or else -(distance to the start + 1). */
static int walk(const TreeNode *node, int start, int *minutes) {
    if (!node) return 0;
    int l = walk(node->left, start, minutes), r = walk(node->right, start, minutes);
    if (node->val == start) {
        *minutes = imax(l, r);
        return -1;
    }
    if (l >= 0 && r >= 0) return imax(l, r) + 1;
    int distance = -imin(l, r), other = imax(l, r);
    *minutes = imax(*minutes, distance + other);
    return -(distance + 1);
}

int amount_of_time(const TreeNode *root, int start) {
    int minutes = 0;
    walk(root, start, &minutes);
    return minutes;
}
//// test
static int time_and_free(TreeNode *root, int start) {
    int result = amount_of_time(root, start);
    tree_free(root);
    return result;
}

TEST(examples) {
    CHECK_INT(4, time_and_free(TREE(1, 5, 3, NIL, 4, 10, 6, 9, 2), 3));
    CHECK_INT(0, time_and_free(TREE(1), 1));
    CHECK_INT(3, time_and_free(TREE(1, 2, NIL, 3, NIL, 4), 4));
    CHECK_INT(2, time_and_free(TREE(1, 2, 3), 2));
}
