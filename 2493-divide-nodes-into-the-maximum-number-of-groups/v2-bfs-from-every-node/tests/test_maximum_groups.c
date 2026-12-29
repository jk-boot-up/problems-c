#include "maximum_groups.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, magnificent_sets(6, ROWS(2, {1, 2}, {1, 4}, {1, 5}, {2, 6}, {2, 3}, {4, 6})));
    CHECK_INT(-1, magnificent_sets(3, ROWS(2, {1, 2}, {2, 3}, {3, 1})));
    CHECK_INT(5, magnificent_sets(5, ROWS(2, {1, 2}, {3, 4})));
    CHECK_INT(3, magnificent_sets(4, ROWS(2, {1, 2}, {2, 3}, {3, 4}, {4, 1})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
