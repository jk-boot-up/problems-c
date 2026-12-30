//// h
/* Tree node with a pointer to its right neighbour on the same level. */
typedef struct Node {
    int val;
    struct Node *left, *right, *next;
} Node;

/* Fills in every next pointer (all are NULL at first) and returns the root. */
Node *connect(Node *root);
//// v1
static int count(const Node *n) { return n ? 1 + count(n->left) + count(n->right) : 0; }

Node *connect(Node *root) {
    if (!root) return NULL;
    Node **queue = xmalloc((size_t)count(root) * sizeof *queue);
    int head = 0, tail = 0;
    queue[tail++] = root;
    while (head < tail) {
        Node *prev = NULL;
        for (int level_end = tail; head < level_end; head++) {
            Node *n = queue[head];
            if (prev) prev->next = n;
            prev = n;
            if (n->left) queue[tail++] = n->left;
            if (n->right) queue[tail++] = n->right;
        }
    }
    free(queue);
    return root;
}
//// v2
Node *connect(Node *root) {
    for (Node *level_start = root; level_start; ) {
        Node dummy = {0}, *tail = &dummy; /* collects the next level */
        for (Node *n = level_start; n; n = n->next) {
            if (n->left) tail = tail->next = n->left;
            if (n->right) tail = tail->next = n->right;
        }
        level_start = dummy.next;
    }
    return root;
}
//// test
TEST(example) {
    Node n4 = {.val = 4}, n5 = {.val = 5}, n7 = {.val = 7};
    Node n2 = {2, &n4, &n5, NULL}, n3 = {3, NULL, &n7, NULL}, root = {1, &n2, &n3, NULL};
    CHECK(connect(&root) == &root);
    CHECK(root.next == NULL);
    CHECK(n2.next == &n3 && n3.next == NULL);
    CHECK(n4.next == &n5 && n5.next == &n7 && n7.next == NULL);
}

TEST(empty) {
    CHECK(connect(NULL) == NULL);
}
