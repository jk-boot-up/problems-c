//// h
typedef struct Node {
    int val;
    struct Node *left, *right;
    struct Node *next; /* the right neighbour on the same level, or NULL; NULL everywhere at first */
} Node;

/* Sets next in all nodes of a tree in which all levels are full. root may be NULL. */
void connect(Node *root);
//// v1
void connect(Node *root) {
    if (!root) return;
    int width = 1, head = 0, tail = 0; /* width of the lowest level */
    for (const Node *n = root; n->left; n = n->left) width *= 2;
    Node **queue = xmalloc((size_t)(2 * width) * sizeof *queue);
    queue[tail++] = root;
    while (head < tail) {
        for (int level_end = tail; head < level_end; head++) {
            Node *node = queue[head];
            if (head + 1 < level_end) node->next = queue[head + 1];
            if (node->left) queue[tail++] = node->left;
            if (node->right) queue[tail++] = node->right;
        }
    }
    free(queue);
}
//// v2
void connect(Node *root) {
    for (Node *leftmost = root; leftmost && leftmost->left; leftmost = leftmost->left) {
        for (Node *n = leftmost; n; n = n->next) {
            n->left->next = n->right;
            if (n->next) n->right->next = n->next->left;
        }
    }
}
//// sub
The last node of the level keeps `NULL`. This works for every tree, not only for perfect ones. => The last node of the level keeps `NULL`. The way works for every tree; only the size of the queue is computed for a perfect one.
//// test
TEST(perfect_tree) {
    Node n[8] = {{0}};
    for (int i = 1; i < 8; i++) {
        n[i].val = i;
        if (i < 4) {
            n[i].left = &n[2 * i];
            n[i].right = &n[2 * i + 1];
        }
    }
    connect(&n[1]);
    for (int i = 1; i < 8; i++) CHECK(n[i].next == (i == 1 || i == 3 || i == 7 ? NULL : &n[i + 1]));
}

TEST(no_nodes) {
    connect(NULL);
}
