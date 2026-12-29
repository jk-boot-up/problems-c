#include "three_subarrays.h"
#include "test.h"

TEST(examples) {
    int out[3];
    max_sum_of_three_subarrays(INTS(1, 2, 1, 2, 6, 7, 5, 1), 2, out);
    CHECK_ARR(out, 3, 0, 3, 5);
    max_sum_of_three_subarrays(INTS(1, 2, 1, 2, 1, 2, 1, 2, 1), 2, out);
    CHECK_ARR(out, 3, 0, 2, 4);
    max_sum_of_three_subarrays(INTS(1, 9, 2, 8, 7), 1, out);
    CHECK_ARR(out, 3, 1, 3, 4);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
