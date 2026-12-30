//// h
/* A node of a doubly linked list that can have another such list below it. */
typedef struct Node Node;
struct Node {
    int val;
    Node *prev, *next, *child;
};

/*
 * Puts every child list between its node and the next one, on all levels, and returns the head of the single list. No nodes
 * are created or freed.
 */
Node *flatten(Node *head);
//// v1
typedef struct {
    Node **data;
    int size, capacity;
} Stack;

static void push(Stack *s, Node *node) {
    if (!node) return;
    if (s->size == s->capacity) {
        s->capacity = 2 * s->capacity + 8;
        s->data = xrealloc(s->data, (size_t)s->capacity * sizeof(Node *));
    }
    s->data[s->size++] = node;
}

Node *flatten(Node *head) {
    Stack stack = {0};
    Node *last = NULL;
    push(&stack, head);
    while (stack.size > 0) {
        Node *node = stack.data[--stack.size];
        push(&stack, node->next);
        push(&stack, node->child);
        node->child = NULL;
        node->prev = last;
        if (last) last->next = node;
        last = node;
    }
    free(stack.data);
    return head;
}
//// v2
Node *flatten(Node *head) {
    for (Node *at = head; at; at = at->next) {
        if (!at->child) continue;
        Node *tail = at->child;
        while (tail->next) tail = tail->next;
        tail->next = at->next;
        if (at->next) at->next->prev = tail;
        at->next = at->child;
        at->child->prev = at;
        at->child = NULL;
    }
    return head;
}
//// test
/* Links the nodes from first to last and gives them their numbers. */
static void link_nodes(Node *nodes, int first, int last) {
    for (int i = first; i <= last; i++) {
        nodes[i] = (Node){.val = i, .prev = i > first ? &nodes[i - 1] : NULL, .next = i < last ? &nodes[i + 1] : NULL};
    }
}

static void check(const int *expected, int n, const Node *node) {
    const Node *before = NULL;
    for (int i = 0; i < n; i++) {
        CHECK(node != NULL);
        if (!node) return;
        CHECK_INT(expected[i], node->val);
        CHECK(node->prev == before && !node->child);
        before = node;
        node = node->next;
    }
    CHECK(!node);
}

TEST(examples) {
    Node a[13], b[4];
    link_nodes(a, 1, 6);
    link_nodes(a, 7, 10);
    link_nodes(a, 11, 12);
    a[3].child = &a[7];
    a[8].child = &a[11];
    check(INTS(1, 2, 3, 7, 8, 11, 12, 9, 10, 4, 5, 6), flatten(&a[1]));
    link_nodes(b, 1, 2);
    link_nodes(b, 3, 3);
    b[1].child = &b[3];
    check(INTS(1, 3, 2), flatten(&b[1]));
    CHECK(!flatten(NULL));
}
