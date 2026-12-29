#include "reorder_list.h"
#include "list_node.h"
#include "test.h"

static ListNode *reorder(ListNode *head) {
    reorder_list(head);
    return head;
}

TEST(examples) {
    CHECK_LIST("[1,4,2,3]", reorder(LIST(1, 2, 3, 4)));
    CHECK_LIST("[1,5,2,4,3]", reorder(LIST(1, 2, 3, 4, 5)));
    CHECK_LIST("[1]", reorder(LIST(1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
