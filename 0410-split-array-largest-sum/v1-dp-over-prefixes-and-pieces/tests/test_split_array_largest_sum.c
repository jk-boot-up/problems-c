#include "split_array_largest_sum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(18, split_array(INTS(7, 2, 5, 10, 8), 2));
    CHECK_INT(9, split_array(INTS(1, 2, 3, 4, 5), 2));
    CHECK_INT(4, split_array(INTS(1, 4, 4), 3));
    CHECK_INT(0, split_array(INTS(0), 1));
    CHECK_INT(32, split_array(INTS(7, 2, 5, 10, 8), 1));
    CHECK_INT(10, split_array(INTS(7, 2, 5, 10, 8), 5));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
