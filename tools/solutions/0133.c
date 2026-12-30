//// h
/* Node of an undirected graph, with a value from 1 to 100 that no other node has. */
typedef struct Node {
    int val;
    int count; /* number of neighbors */
    struct Node **neighbors;
} Node;

/* Copies the graph reachable from node. The caller frees every copy and its neighbors array. */
Node *clone_graph(const Node *node);
//// v1
static long long address(const Node *n) { return (long long)(intptr_t)n; }

static Node *clone(const Node *node, HashMap *copy_of) {
    long long *existing = map_find(copy_of, address(node));
    if (existing) return (Node *)(intptr_t)*existing;
    Node *copy = xmalloc(sizeof *copy);
    *copy = (Node){node->val, node->count, xmalloc((size_t)(node->count + 1) * sizeof(Node *))};
    map_put(copy_of, address(node), address(copy)); /* before the recursion, so that cycles end */
    for (int i = 0; i < node->count; i++) copy->neighbors[i] = clone(node->neighbors[i], copy_of);
    return copy;
}

Node *clone_graph(const Node *node) {
    if (!node) return NULL;
    HashMap copy_of = {0};
    Node *copy = clone(node, &copy_of);
    map_free(&copy_of);
    return copy;
}
//// v2
static long long address(const Node *n) { return (long long)(intptr_t)n; }

static Node *find(const HashMap *copy_of, const Node *n) { return (Node *)(intptr_t)map_get(copy_of, address(n), 0); }

static Node *new_copy(HashMap *copy_of, const Node *n) {
    Node *copy = xmalloc(sizeof *copy);
    *copy = (Node){n->val, n->count, xmalloc((size_t)(n->count + 1) * sizeof(Node *))};
    map_put(copy_of, address(n), address(copy));
    return copy;
}

Node *clone_graph(const Node *node) {
    if (!node) return NULL;
    HashMap copy_of = {0};
    const Node *queue[100]; /* values are distinct and at most 100, so there are at most 100 nodes */
    int head = 0, tail = 0;
    new_copy(&copy_of, node);
    queue[tail++] = node;
    while (head < tail) {
        const Node *cur = queue[head++];
        Node *copy = find(&copy_of, cur);
        for (int i = 0; i < cur->count; i++) {
            const Node *nb = cur->neighbors[i];
            Node *nb_copy = find(&copy_of, nb);
            if (!nb_copy) {
                nb_copy = new_copy(&copy_of, nb);
                queue[tail++] = nb;
            }
            copy->neighbors[i] = nb_copy;
        }
    }
    Node *result = find(&copy_of, node);
    map_free(&copy_of);
    return result;
}
//// test
/* Stores every node reachable from n at out[val]. */
static void collect(Node *n, Node *out[5]) {
    if (out[n->val]) return;
    out[n->val] = n;
    for (int i = 0; i < n->count; i++) collect(n->neighbors[i], out);
}

TEST(square) {
    Node nodes[5];
    Node *links[5][2] = {{NULL}, {&nodes[2], &nodes[4]}, {&nodes[1], &nodes[3]}, {&nodes[2], &nodes[4]}, {&nodes[1], &nodes[3]}};
    for (int v = 1; v <= 4; v++) nodes[v] = (Node){v, 2, links[v]};
    Node *copies[5] = {NULL};
    collect(clone_graph(&nodes[1]), copies);
    for (int v = 1; v <= 4; v++) {
        CHECK(copies[v] && copies[v] != &nodes[v]);
        CHECK_INT(2, copies[v]->count);
        for (int i = 0; i < 2; i++) CHECK(copies[v]->neighbors[i] == copies[links[v][i]->val]);
    }
    for (int v = 1; v <= 4; v++) {
        free(copies[v]->neighbors);
        free(copies[v]);
    }
}

TEST(single_node_and_empty) {
    Node *copy = clone_graph(&(Node){1, 0, NULL});
    CHECK_INT(1, copy->val);
    CHECK_INT(0, copy->count);
    free(copy->neighbors);
    free(copy);
    CHECK(clone_graph(NULL) == NULL);
}
