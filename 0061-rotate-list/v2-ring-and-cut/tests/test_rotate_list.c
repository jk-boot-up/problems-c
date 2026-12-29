#include "rotate_list.h"
#include "list_node.h"
#include "test.h"

TEST(by_two) {
    CHECK_LIST("[4,5,1,2,3]", rotate_right(LIST(1, 2, 3, 4, 5), 2));
}

TEST(k_larger_than_length) {
    CHECK_LIST("[2,0,1]", rotate_right(LIST(0, 1, 2), 4));
}

TEST(empty) {
    CHECK(rotate_right(NULL, 3) == NULL);
}

int main(void) {
    RUN(by_two);
    RUN(k_larger_than_length);
    RUN(empty);
    return test_failures != 0;
}
