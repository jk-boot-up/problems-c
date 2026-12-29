#include "zero_array_two.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, min_zero_array(INTS(2, 0, 2), ROWS(3, {0, 2, 1}, {0, 2, 1}, {1, 1, 3})));
    CHECK_INT(-1, min_zero_array(INTS(4, 3, 2, 1), ROWS(3, {1, 3, 2}, {0, 2, 1})));
    CHECK_INT(0, min_zero_array(INTS(0, 0), ROWS(3, {0, 1, 1})));
    CHECK_INT(3, min_zero_array(INTS(0, 8), ROWS(3, {0, 1, 4}, {0, 0, 5}, {1, 1, 4})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
