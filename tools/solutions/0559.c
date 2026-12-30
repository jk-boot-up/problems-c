//// h
/* A node with any number of children, which lie side by side in an array. */
typedef struct Node {
    int val;
    int count; /* number of children */
    const struct Node *children;
} Node;

/* Returns the number of levels of the tree; root may be NULL. */
int max_depth(const Node *root);
//// v1
int max_depth(const Node *root) {
    if (!root) return 0;
    int deepest = 0;
    for (int i = 0; i < root->count; i++) deepest = imax(deepest, max_depth(&root->children[i]));
    return deepest + 1;
}
//// v2
int max_depth(const Node *root) {
    if (!root) return 0;
    const Node **queue = xmalloc(sizeof *queue);
    int head = 0, tail = 0, capacity = 1, depth = 0;
    queue[tail++] = root;
    while (head < tail) {
        depth++;
        for (int level_end = tail; head < level_end; head++) {
            const Node *n = queue[head];
            if (tail + n->count > capacity) {
                capacity = 2 * (tail + n->count);
                queue = xrealloc(queue, (size_t)capacity * sizeof *queue);
            }
            for (int i = 0; i < n->count; i++) queue[tail++] = &n->children[i];
        }
    }
    free(queue);
    return depth;
}
//// test
#define NODES(...) (const Node[]){__VA_ARGS__}
#define LEAF(v) {.val = (v)}
#define N(v, ...) {.val = (v), .count = (int)(sizeof(NODES(__VA_ARGS__)) / sizeof(Node)), .children = NODES(__VA_ARGS__)}

TEST(examples) {
    Node small = N(1, N(3, LEAF(5), LEAF(6)), LEAF(2), LEAF(4)), single = LEAF(1);
    CHECK_INT(3, max_depth(&small));
    CHECK_INT(0, max_depth(NULL));
    CHECK_INT(1, max_depth(&single));
    Node large = N(1, LEAF(2), N(3, LEAF(6), N(7, N(11, LEAF(14)))), N(4, N(8, LEAF(12))), N(5, N(9, LEAF(13)), LEAF(10)));
    CHECK_INT(5, max_depth(&large));
}
