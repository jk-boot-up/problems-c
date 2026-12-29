#include "four_divisors.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(32, sum_four_divisors(INTS(21, 4, 7)));
    CHECK_INT(64, sum_four_divisors(INTS(21, 21)));
    CHECK_INT(0, sum_four_divisors(INTS(1, 2, 3, 4, 5)));
    CHECK_INT(33, sum_four_divisors(INTS(8, 10, 16)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
