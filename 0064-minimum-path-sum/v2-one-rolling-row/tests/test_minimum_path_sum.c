#include "minimum_path_sum.h"
#include "test.h"

TEST(square) {
    CHECK_INT(7, min_path_sum(GRID(3, {1, 3, 1}, {1, 5, 1}, {4, 2, 1})));
}

TEST(wide) {
    CHECK_INT(12, min_path_sum(GRID(3, {1, 2, 3}, {4, 5, 6})));
}

TEST(single) {
    CHECK_INT(5, min_path_sum(GRID(1, {5})));
}

int main(void) {
    RUN(square);
    RUN(wide);
    RUN(single);
    return test_failures != 0;
}
