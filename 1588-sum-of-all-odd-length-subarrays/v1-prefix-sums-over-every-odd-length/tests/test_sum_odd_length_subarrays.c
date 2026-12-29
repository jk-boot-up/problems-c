#include "sum_odd_length_subarrays.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(58, sum_odd_length_subarrays(INTS(1, 4, 2, 5, 3)));
    CHECK_INT(3, sum_odd_length_subarrays(INTS(1, 2)));
    CHECK_INT(66, sum_odd_length_subarrays(INTS(10, 11, 12)));
    CHECK_INT(7, sum_odd_length_subarrays(INTS(7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
