#include "reverse_linked_list.h"
#include "list_node.h"
#include "test.h"

TEST(five) {
    CHECK_LIST("[5,4,3,2,1]", reverse_list(LIST(1, 2, 3, 4, 5)));
}

TEST(empty_and_single) {
    CHECK(reverse_list(NULL) == NULL);
    CHECK_LIST("[1]", reverse_list(LIST(1)));
}

int main(void) {
    RUN(five);
    RUN(empty_and_single);
    return test_failures != 0;
}
