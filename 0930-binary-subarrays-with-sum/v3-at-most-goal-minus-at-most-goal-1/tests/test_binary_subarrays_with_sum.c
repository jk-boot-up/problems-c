#include "binary_subarrays_with_sum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, num_subarrays_with_sum(INTS(1, 0, 1, 0, 1), 2));
    CHECK_INT(15, num_subarrays_with_sum(INTS(0, 0, 0, 0, 0), 0));
    CHECK_INT(0, num_subarrays_with_sum(INTS(0, 0), 1));
    CHECK_INT(4, num_subarrays_with_sum(INTS(0, 1, 0, 0), 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
