#include "binary_list_to_integer.h"
#include "list_node.h"
#include "test.h"

static int value_and_free(ListNode *head) {
    int value = get_decimal_value(head);
    list_free(head);
    return value;
}

TEST(examples) {
    CHECK_INT(5, value_and_free(LIST(1, 0, 1)));
    CHECK_INT(0, value_and_free(LIST(0)));
    CHECK_INT(18880, value_and_free(LIST(1, 0, 0, 1, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
