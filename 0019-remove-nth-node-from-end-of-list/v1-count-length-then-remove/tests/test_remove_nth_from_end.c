#include "remove_nth_from_end.h"
#include "list_node.h"
#include "test.h"

TEST(middle) {
    CHECK_LIST("[1,2,3,5]", remove_nth_from_end(LIST(1, 2, 3, 4, 5), 2));
}

TEST(only_node) {
    CHECK(remove_nth_from_end(LIST(1), 1) == NULL);
}

TEST(head) {
    CHECK_LIST("[2]", remove_nth_from_end(LIST(1, 2), 2));
}

int main(void) {
    RUN(middle);
    RUN(only_node);
    RUN(head);
    return test_failures != 0;
}
