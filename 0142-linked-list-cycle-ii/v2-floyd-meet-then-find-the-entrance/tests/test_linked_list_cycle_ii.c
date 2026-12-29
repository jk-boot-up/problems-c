#include "linked_list_cycle_ii.h"
#include "list_node.h"
#include "test.h"

TEST(cycle) {
    ListNode n[4] = {{3, &n[1]}, {2, &n[2]}, {0, &n[3]}, {-4, &n[1]}};
    CHECK(detect_cycle(n) == &n[1]);
    ListNode m[2] = {{1, &m[1]}, {2, &m[0]}};
    CHECK(detect_cycle(m) == &m[0]);
}

TEST(no_cycle) {
    ListNode *head = LIST(1, 2, 3);
    CHECK(detect_cycle(head) == NULL);
    list_free(head);
}

int main(void) {
    RUN(cycle);
    RUN(no_cycle);
    return test_failures != 0;
}
