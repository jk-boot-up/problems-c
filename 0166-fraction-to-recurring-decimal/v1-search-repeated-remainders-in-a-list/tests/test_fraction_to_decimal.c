#include "fraction_to_decimal.h"
#include "test.h"

TEST(examples) {
    CHECK_STR_FREE("0.5", fraction_to_decimal(1, 2));
    CHECK_STR_FREE("2", fraction_to_decimal(2, 1));
    CHECK_STR_FREE("0.(012)", fraction_to_decimal(4, 333));
    CHECK_STR_FREE("0.1(6)", fraction_to_decimal(1, 6));
    CHECK_STR_FREE("-6.25", fraction_to_decimal(-50, 8));
    CHECK_STR_FREE("0", fraction_to_decimal(0, -5));
}

TEST(extremes) {
    CHECK_STR_FREE("0.0000000004656612873077392578125", fraction_to_decimal(-1, INT_MIN));
    CHECK_STR_FREE("2147483648", fraction_to_decimal(INT_MIN, -1));
}

int main(void) {
    RUN(examples);
    RUN(extremes);
    return test_failures != 0;
}
