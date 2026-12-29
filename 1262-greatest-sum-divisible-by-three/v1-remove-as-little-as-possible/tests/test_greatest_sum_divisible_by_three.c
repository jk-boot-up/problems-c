#include "greatest_sum_divisible_by_three.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(18, max_sum_div_three(INTS(3, 6, 5, 1, 8)));
    CHECK_INT(0, max_sum_div_three(INTS(4)));
    CHECK_INT(12, max_sum_div_three(INTS(1, 2, 3, 4, 4)));
    CHECK_INT(15, max_sum_div_three(INTS(2, 6, 2, 2, 7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
