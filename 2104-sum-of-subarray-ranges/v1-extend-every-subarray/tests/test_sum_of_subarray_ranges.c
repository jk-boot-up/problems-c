#include "sum_of_subarray_ranges.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, sub_array_ranges(INTS(1, 2, 3)));
    CHECK_INT(4, sub_array_ranges(INTS(1, 3, 3)));
    CHECK_INT(59, sub_array_ranges(INTS(4, -2, -3, 4, 1)));
    CHECK_INT(0, sub_array_ranges(INTS(7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
