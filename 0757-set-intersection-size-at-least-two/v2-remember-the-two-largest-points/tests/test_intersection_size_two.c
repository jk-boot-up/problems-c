#include "intersection_size_two.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, intersection_size_two(ROWS(2, {1, 3}, {3, 7}, {8, 9})));
    CHECK_INT(3, intersection_size_two(ROWS(2, {1, 3}, {1, 4}, {2, 5}, {3, 5})));
    CHECK_INT(5, intersection_size_two(ROWS(2, {1, 2}, {2, 3}, {2, 4}, {4, 5})));
    CHECK_INT(2, intersection_size_two(ROWS(2, {0, 1})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
