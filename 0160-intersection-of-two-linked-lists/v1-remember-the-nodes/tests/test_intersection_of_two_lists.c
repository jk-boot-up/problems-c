#include "intersection_of_two_lists.h"
#include "list_node.h"
#include "test.h"

TEST(shared) {
    ListNode n[] = {{8, &n[1]}, {4, &n[2]}, {5, NULL}};
    ListNode a[] = {{4, &a[1]}, {1, &n[0]}};
    ListNode b[] = {{5, &b[1]}, {6, &b[2]}, {1, &n[0]}};
    CHECK(get_intersection_node(a, b) == &n[0]);
}

TEST(disjoint) {
    ListNode *a = LIST(2, 6, 4), *b = LIST(1, 5);
    CHECK(get_intersection_node(a, b) == NULL);
    list_free(a);
    list_free(b);
}

int main(void) {
    RUN(shared);
    RUN(disjoint);
    return test_failures != 0;
}
