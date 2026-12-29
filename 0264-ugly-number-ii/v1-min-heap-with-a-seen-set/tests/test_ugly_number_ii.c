#include "ugly_number_ii.h"
#include "test.h"

TEST(nth) {
    CHECK_INT(1, nth_ugly_number(1));
    CHECK_INT(2, nth_ugly_number(2));
    CHECK_INT(8, nth_ugly_number(7));
    CHECK_INT(12, nth_ugly_number(10));
    CHECK_INT(15, nth_ugly_number(11));
    CHECK_INT(2123366400, nth_ugly_number(1690));
}

int main(void) {
    RUN(nth);
    return test_failures != 0;
}
