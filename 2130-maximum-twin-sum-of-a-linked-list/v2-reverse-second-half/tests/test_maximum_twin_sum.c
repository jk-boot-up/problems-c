#include "maximum_twin_sum.h"
#include "list_node.h"
#include "test.h"

static int twin_sum(ListNode *head) {
    int result = pair_sum(head);
    list_free(head);
    return result;
}

TEST(examples) {
    CHECK_INT(6, twin_sum(LIST(5, 4, 2, 1)));
    CHECK_INT(7, twin_sum(LIST(4, 2, 2, 3)));
    CHECK_INT(100001, twin_sum(LIST(1, 100000)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
