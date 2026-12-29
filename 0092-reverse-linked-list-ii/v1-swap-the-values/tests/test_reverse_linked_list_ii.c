#include "reverse_linked_list_ii.h"
#include "list_node.h"
#include "test.h"

TEST(middle) {
    CHECK_LIST("[1,4,3,2,5]", reverse_between(LIST(1, 2, 3, 4, 5), 2, 4));
}

TEST(single) {
    CHECK_LIST("[5]", reverse_between(LIST(5), 1, 1));
}

TEST(whole) {
    CHECK_LIST("[3,2,1]", reverse_between(LIST(1, 2, 3), 1, 3));
}

int main(void) {
    RUN(middle);
    RUN(single);
    RUN(whole);
    return test_failures != 0;
}
