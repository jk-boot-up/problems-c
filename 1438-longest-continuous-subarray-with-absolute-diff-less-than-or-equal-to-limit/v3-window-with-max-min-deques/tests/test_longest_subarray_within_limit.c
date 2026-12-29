#include "longest_subarray_within_limit.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, longest_subarray(INTS(8, 2, 4, 7), 4));
    CHECK_INT(4, longest_subarray(INTS(10, 1, 2, 4, 7, 2), 5));
    CHECK_INT(3, longest_subarray(INTS(4, 2, 2, 2, 4, 4, 2, 2), 0));
    CHECK_INT(1, longest_subarray(INTS(5), 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
