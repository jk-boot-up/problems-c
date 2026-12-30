//// h
/* A node with any number of children, which lie side by side in an array. */
typedef struct Node {
    int val;
    int count; /* number of children */
    const struct Node *children;
} Node;

/* Returns the values in preorder: a node, then its subtrees from left to right. root may be NULL. */
Vec preorder(const Node *root);
//// v1
static void visit(const Node *node, Vec *out) {
    vec_push(out, node->val);
    for (int i = 0; i < node->count; i++) visit(&node->children[i], out);
}

Vec preorder(const Node *root) {
    Vec out = {0};
    if (root) visit(root, &out);
    return out;
}
//// v2
Vec preorder(const Node *root) {
    Vec out = {0};
    if (!root) return out;
    const Node **stack = xmalloc(sizeof *stack);
    int size = 0, capacity = 1;
    stack[size++] = root;
    while (size > 0) {
        const Node *n = stack[--size];
        vec_push(&out, n->val);
        if (size + n->count > capacity) {
            capacity = 2 * (size + n->count);
            stack = xrealloc(stack, (size_t)capacity * sizeof *stack);
        }
        for (int i = n->count - 1; i >= 0; i--) stack[size++] = &n->children[i];
    }
    free(stack);
    return out;
}
//// test
#define NODES(...) (const Node[]){__VA_ARGS__}
#define LEAF(v) {.val = (v)}
#define N(v, ...) {.val = (v), .count = (int)(sizeof(NODES(__VA_ARGS__)) / sizeof(Node)), .children = NODES(__VA_ARGS__)}

TEST(examples) {
    Node small = N(1, N(3, LEAF(5), LEAF(6)), LEAF(2), LEAF(4));
    CHECK_VEC("[1,3,5,6,2,4]", preorder(&small));
    CHECK_VEC("[]", preorder(NULL));
    Node large = N(1, LEAF(2), N(3, LEAF(6), N(7, N(11, LEAF(14)))), N(4, N(8, LEAF(12))), N(5, N(9, LEAF(13)), LEAF(10)));
    CHECK_VEC("[1,2,3,6,7,11,14,4,8,12,5,9,13,10]", preorder(&large));
}
