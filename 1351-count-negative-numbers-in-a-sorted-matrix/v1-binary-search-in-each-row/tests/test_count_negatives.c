#include "count_negatives.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(8, count_negatives(GRID(4, {4, 3, 2, -1}, {3, 2, 1, -1}, {1, 1, -1, -2}, {-1, -1, -2, -3})));
    CHECK_INT(0, count_negatives(GRID(2, {3, 2}, {1, 0})));
    CHECK_INT(1, count_negatives(GRID(1, {-1})));
    CHECK_INT(3, count_negatives(GRID(3, {5, 1, 0}, {-5, -5, -5})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
