#include "longest_monotonic_subarray.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, longest_monotonic_subarray(INTS(1, 4, 3, 3, 2)));
    CHECK_INT(1, longest_monotonic_subarray(INTS(3, 3, 3, 3)));
    CHECK_INT(3, longest_monotonic_subarray(INTS(3, 2, 1)));
    CHECK_INT(4, longest_monotonic_subarray(INTS(5, 1, 2, 3, 9, 4)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
