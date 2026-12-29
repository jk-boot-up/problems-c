#include "reverse_integer.h"
#include "test.h"

TEST(reverses) {
    CHECK_INT(321, reverse(123));
    CHECK_INT(-321, reverse(-123));
    CHECK_INT(21, reverse(120));
    CHECK_INT(0, reverse(0));
    CHECK_INT(0, reverse(1534236469));
    CHECK_INT(0, reverse(INT_MIN));
    CHECK_INT(2147483641, reverse(1463847412));
}

int main(void) {
    RUN(reverses);
    return test_failures != 0;
}
