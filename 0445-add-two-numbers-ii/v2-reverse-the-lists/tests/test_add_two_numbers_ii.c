#include "add_two_numbers_ii.h"
#include "list_node.h"
#include "test.h"

static ListNode *add(ListNode *a, ListNode *b) {
    ListNode *sum = add_two_numbers(a, b);
    list_free(a);
    list_free(b);
    return sum;
}

TEST(examples) {
    CHECK_LIST("[7,8,0,7]", add(LIST(7, 2, 4, 3), LIST(5, 6, 4)));
    CHECK_LIST("[8,0,7]", add(LIST(2, 4, 3), LIST(5, 6, 4)));
    CHECK_LIST("[0]", add(LIST(0), LIST(0)));
    CHECK_LIST("[1,0]", add(LIST(5), LIST(5)));
    CHECK_LIST("[1,0,0,0]", add(LIST(9, 9, 9), LIST(1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
