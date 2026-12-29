#include "distinct_window_sum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(15, maximum_subarray_sum(INTS(1, 5, 4, 2, 9, 9, 9), 3));
    CHECK_INT(0, maximum_subarray_sum(INTS(4, 4, 4), 3));
    CHECK_INT(9, maximum_subarray_sum(INTS(9, 9), 1));
    CHECK_INT(12, maximum_subarray_sum(INTS(1, 2, 1, 5, 6), 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
