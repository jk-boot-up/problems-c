#include "divide_two_integers.h"
#include "test.h"

TEST(divides) {
    CHECK_INT(3, divide(10, 3));
    CHECK_INT(-2, divide(7, -3));
    CHECK_INT(INT_MAX, divide(INT_MIN, -1));
    CHECK_INT(INT_MIN, divide(INT_MIN, 1));
    CHECK_INT(1, divide(1, 1));
    CHECK_INT(0, divide(0, 5));
    CHECK_INT(1073741823, divide(INT_MAX, 2));
    CHECK_INT(1, divide(INT_MIN, INT_MIN));
}

int main(void) {
    RUN(divides);
    return test_failures != 0;
}
