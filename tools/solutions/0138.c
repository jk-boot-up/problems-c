//// h
/* List node with an extra pointer to any node of the list, or NULL. */
typedef struct Node {
    int val;
    struct Node *next;
    struct Node *random;
} Node;

/* Returns a copy that shares no node with the original. The caller frees every node. */
Node *copy_random_list(Node *head);
//// v1
static Node *copy_of(const HashMap *copies, const Node *node) {
    return (Node *)(intptr_t)map_get(copies, (long long)(intptr_t)node, 0); /* NULL has no copy */
}

Node *copy_random_list(Node *head) {
    HashMap copies = {0}; /* address of a node -> address of its copy */
    for (Node *n = head; n; n = n->next) {
        Node *copy = xmalloc(sizeof *copy);
        copy->val = n->val;
        map_put(&copies, (long long)(intptr_t)n, (long long)(intptr_t)copy);
    }
    for (Node *n = head; n; n = n->next) {
        Node *copy = copy_of(&copies, n);
        copy->next = copy_of(&copies, n->next);
        copy->random = copy_of(&copies, n->random);
    }
    Node *result = copy_of(&copies, head);
    map_free(&copies);
    return result;
}
//// v2
Node *copy_random_list(Node *head) {
    for (Node *n = head; n; n = n->next->next) { /* A -> A' -> B -> B' */
        Node *copy = xmalloc(sizeof *copy);
        *copy = (Node){n->val, n->next, NULL};
        n->next = copy;
    }
    for (Node *n = head; n; n = n->next->next) {
        n->next->random = n->random ? n->random->next : NULL;
    }
    Node dummy = {0}, *tail = &dummy;
    for (Node *n = head; n; n = n->next) { /* take the two lists apart */
        tail->next = n->next;
        tail = tail->next;
        n->next = tail->next;
    }
    return dummy.next;
}
//// sub
`copy.random = original.random == NULL ? NULL : original.random.next`. => `copy->random = original->random ? original->random->next : NULL`.
//// test
static const int SPEC[5][2] = {{7, -1}, {13, 0}, {11, 4}, {10, 2}, {1, 0}}; /* value, index of random */

/* Checks a list against SPEC. */
static void check_list(Node *head) {
    Node *order[5];
    int n = 0;
    for (Node *p = head; p && n < 5; p = p->next) order[n++] = p;
    CHECK_INT(5, n);
    for (int i = 0; i < n; i++) {
        CHECK_INT(SPEC[i][0], order[i]->val);
        CHECK(order[i]->random == (SPEC[i][1] < 0 ? NULL : order[SPEC[i][1]]));
    }
    CHECK(order[4]->next == NULL);
}

TEST(deep_copy) {
    Node nodes[5];
    for (int i = 0; i < 5; i++) {
        nodes[i] = (Node){SPEC[i][0], i < 4 ? &nodes[i + 1] : NULL, SPEC[i][1] < 0 ? NULL : &nodes[SPEC[i][1]]};
    }
    Node *copy = copy_random_list(nodes);
    check_list(copy);
    check_list(nodes); /* the original must be restored */
    for (Node *a = nodes, *b = copy; a && b; a = a->next) {
        CHECK(a != b);
        Node *next = b->next;
        free(b);
        b = next;
    }
}

TEST(empty) {
    CHECK(copy_random_list(NULL) == NULL);
}
