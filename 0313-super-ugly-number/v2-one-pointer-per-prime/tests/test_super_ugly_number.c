#include "super_ugly_number.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(32, nth_super_ugly_number(12, INTS(2, 7, 13, 19)));
    CHECK_INT(1, nth_super_ugly_number(1, INTS(2, 3, 5)));
    CHECK_INT(12, nth_super_ugly_number(10, INTS(2, 3, 5)));
    CHECK_INT(1024, nth_super_ugly_number(11, INTS(2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
