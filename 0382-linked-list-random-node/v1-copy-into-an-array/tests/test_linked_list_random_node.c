#include "linked_list_random_node.h"
#include "list_node.h"
#include "test.h"

TEST(single_node) {
    ListNode *list = LIST(5);
    RandomNode *r = random_node_create(list);
    CHECK_INT(5, random_node_get(r));
    random_node_free(r);
    list_free(list);
}

TEST(roughly_uniform) {
    srand(42);
    ListNode *list = LIST(1, 2, 3, 4);
    RandomNode *r = random_node_create(list);
    int seen[5] = {0};
    for (int i = 0; i < 40000; i++) seen[random_node_get(r)]++;
    for (int v = 1; v <= 4; v++) CHECK(abs(seen[v] - 10000) < 800);
    random_node_free(r);
    list_free(list);
}

int main(void) {
    RUN(single_node);
    RUN(roughly_uniform);
    return test_failures != 0;
}
