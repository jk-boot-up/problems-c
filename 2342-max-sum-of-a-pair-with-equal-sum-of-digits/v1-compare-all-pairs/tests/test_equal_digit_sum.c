#include "equal_digit_sum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(54, maximum_sum(INTS(18, 43, 36, 13, 7)));
    CHECK_INT(-1, maximum_sum(INTS(10, 12, 19, 14)));
    CHECK_INT(1999999998, maximum_sum(INTS(999999999, 999999999)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
