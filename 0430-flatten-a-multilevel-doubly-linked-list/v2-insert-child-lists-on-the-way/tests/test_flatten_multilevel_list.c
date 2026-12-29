#include "flatten_multilevel_list.h"
#include "test.h"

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

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
