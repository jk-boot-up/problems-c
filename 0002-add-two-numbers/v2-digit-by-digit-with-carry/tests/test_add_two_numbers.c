#include "add_two_numbers.h"
#include "list_node.h"
#include "test.h"

static ListNode *add_and_free(ListNode *a, ListNode *b) {
    ListNode *sum = add_two_numbers(a, b);
    list_free(a);
    list_free(b);
    return sum;
}

TEST(example1) {
    CHECK_LIST("[7,0,8]", add_and_free(LIST(2, 4, 3), LIST(5, 6, 4)));
}

TEST(zeros) {
    CHECK_LIST("[0]", add_and_free(LIST(0), LIST(0)));
}

TEST(carry_out) {
    CHECK_LIST("[8,9,0,0,1]", add_and_free(LIST(9, 9, 9, 9), LIST(9, 9)));
}

int main(void) {
    RUN(example1);
    RUN(zeros);
    RUN(carry_out);
    return test_failures != 0;
}
