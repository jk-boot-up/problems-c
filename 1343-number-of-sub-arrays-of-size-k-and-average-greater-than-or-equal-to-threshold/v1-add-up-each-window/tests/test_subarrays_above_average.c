#include "subarrays_above_average.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, num_of_subarrays(INTS(2, 2, 2, 2, 5, 5, 5, 8), 3, 4));
    CHECK_INT(6, num_of_subarrays(INTS(11, 13, 17, 23, 29, 31, 7, 5, 2, 3), 3, 5));
    CHECK_INT(1, num_of_subarrays(INTS(7), 1, 7));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
