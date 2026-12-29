#include "maximum_circular_subarray.h"
#include "test.h"

TEST(finds) {
    CHECK_INT(3, max_subarray_sum_circular(INTS(1, -2, 3, -2)));
    CHECK_INT(10, max_subarray_sum_circular(INTS(5, -3, 5)));
    CHECK_INT(-2, max_subarray_sum_circular(INTS(-3, -2, -3)));
    CHECK_INT(4, max_subarray_sum_circular(INTS(3, -1, 2, -1)));
    CHECK_INT(-2, max_subarray_sum_circular(INTS(-2)));
}

int main(void) {
    RUN(finds);
    return test_failures != 0;
}
