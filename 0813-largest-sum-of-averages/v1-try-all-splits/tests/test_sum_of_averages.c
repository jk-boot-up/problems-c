#include "sum_of_averages.h"
#include "test.h"

TEST(examples) {
    CHECK_NEAR(20.0, largest_sum_of_averages(INTS(9, 1, 2, 3, 9), 3));
    CHECK_NEAR(20.5, largest_sum_of_averages(INTS(1, 2, 3, 4, 5, 6, 7), 4));
    CHECK_NEAR(4.0, largest_sum_of_averages(INTS(4), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
