#include "sum_divisible_by_p.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, min_subarray(INTS(3, 1, 4, 2), 6));
    CHECK_INT(2, min_subarray(INTS(6, 3, 5, 2), 9));
    CHECK_INT(0, min_subarray(INTS(1, 2, 3), 3));
    CHECK_INT(-1, min_subarray(INTS(1, 2, 3), 7));
    CHECK_INT(0, min_subarray(INTS(1000000000, 1000000000, 1000000000), 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
