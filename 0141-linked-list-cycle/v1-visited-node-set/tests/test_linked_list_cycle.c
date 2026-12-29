#include "linked_list_cycle.h"
#include "list_node.h"
#include "test.h"

TEST(cycle) {
    ListNode nodes[4] = {{3, &nodes[1]}, {2, &nodes[2]}, {0, &nodes[3]}, {-4, &nodes[1]}};
    CHECK(has_cycle(nodes));
}

TEST(self_loop) {
    ListNode node = {1, &node};
    CHECK(has_cycle(&node));
}

TEST(no_cycle) {
    ListNode *head = LIST(1, 2);
    CHECK(!has_cycle(head));
    CHECK(!has_cycle(NULL));
    list_free(head);
}

int main(void) {
    RUN(cycle);
    RUN(self_loop);
    RUN(no_cycle);
    return test_failures != 0;
}
