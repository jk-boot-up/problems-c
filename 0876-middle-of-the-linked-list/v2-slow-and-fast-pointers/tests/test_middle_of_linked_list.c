#include "middle_of_linked_list.h"
#include "list_node.h"
#include "test.h"

/* Checks that the middle has this value and that this many nodes begin with it. */
static void check_middle(ListNode *head, int value, int length) {
    ListNode *middle = middle_node(head);
    CHECK_INT(value, middle->val);
    CHECK_INT(length, list_length(middle));
    list_free(head);
}

TEST(examples) {
    check_middle(LIST(1, 2, 3, 4, 5), 3, 3);
    check_middle(LIST(1, 2, 3, 4, 5, 6), 4, 3);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
