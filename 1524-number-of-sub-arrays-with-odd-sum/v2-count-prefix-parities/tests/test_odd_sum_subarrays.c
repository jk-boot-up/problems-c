#include "odd_sum_subarrays.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, num_of_subarrays(INTS(1, 3, 5)));
    CHECK_INT(0, num_of_subarrays(INTS(2, 4, 6)));
    CHECK_INT(16, num_of_subarrays(INTS(1, 2, 3, 4, 5, 6, 7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
