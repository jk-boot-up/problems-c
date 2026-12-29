#include "assign_cookies.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, find_content_children(INTS(1, 2, 3), INTS(1, 1)));
    CHECK_INT(2, find_content_children(INTS(1, 2), INTS(1, 2, 3)));
    CHECK_INT(0, find_content_children(INTS(1), (int[]){0}, 0));
    CHECK_INT(2, find_content_children(INTS(10, 9, 8, 7), INTS(5, 6, 7, 8)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
