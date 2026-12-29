#include "clone_graph.h"
#include "test.h"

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

int main(void) {
    RUN(square);
    RUN(single_node_and_empty);
    return test_failures != 0;
}
