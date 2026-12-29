#include "add_digits.h"
#include "test.h"

TEST(roots) {
    CHECK_INT(2, add_digits(38));
    CHECK_INT(0, add_digits(0));
    CHECK_INT(9, add_digits(9));
    CHECK_INT(1, add_digits(10));
    CHECK_INT(9, add_digits(18));
    CHECK_INT(1, add_digits(19));
    CHECK_INT(1, add_digits(INT_MAX));
}

int main(void) {
    RUN(roots);
    return test_failures != 0;
}
