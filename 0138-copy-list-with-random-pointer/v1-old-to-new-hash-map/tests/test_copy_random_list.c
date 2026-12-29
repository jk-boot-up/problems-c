#include "copy_random_list.h"
#include "test.h"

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

int main(void) {
    RUN(deep_copy);
    RUN(empty);
    return test_failures != 0;
}
