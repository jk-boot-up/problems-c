#include "find_center_of_star.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, find_center(ROWS(2, {1, 2}, {2, 3}, {4, 2})));
    CHECK_INT(1, find_center(ROWS(2, {1, 2}, {5, 1}, {1, 3}, {1, 4})));
    CHECK_INT(3, find_center(ROWS(2, {1, 3}, {3, 2})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
