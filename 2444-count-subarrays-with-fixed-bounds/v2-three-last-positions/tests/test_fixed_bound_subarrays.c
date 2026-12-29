#include "fixed_bound_subarrays.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, count_subarrays(INTS(1, 3, 5, 2, 7, 5), 1, 5));
    CHECK_INT(10, count_subarrays(INTS(1, 1, 1, 1), 1, 1));
    CHECK_INT(0, count_subarrays(INTS(4, 3), 3, 5));
    CHECK_INT(4, count_subarrays(INTS(2, 1, 5, 3), 1, 5));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
