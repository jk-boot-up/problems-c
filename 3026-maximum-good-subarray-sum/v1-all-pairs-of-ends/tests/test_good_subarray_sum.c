#include "good_subarray_sum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(11, maximum_subarray_sum(INTS(1, 2, 3, 4, 5, 6), 1));
    CHECK_INT(11, maximum_subarray_sum(INTS(-1, 3, 2, 4, 5), 3));
    CHECK_INT(-6, maximum_subarray_sum(INTS(-1, -2, -3, -4), 2));
    CHECK_INT(0, maximum_subarray_sum(INTS(1, 5), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
