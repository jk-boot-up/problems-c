#include "delete_node.h"
#include "list_node.h"
#include "test.h"

TEST(examples) {
    ListNode *head = LIST(4, 5, 1, 9), *other = LIST(4, 5, 1, 9), *pair = LIST(1, 2);
    delete_node(head->next);
    CHECK_LIST("[4,1,9]", head);
    delete_node(other->next->next);
    CHECK_LIST("[4,5,9]", other);
    delete_node(pair);
    CHECK_LIST("[2]", pair);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
