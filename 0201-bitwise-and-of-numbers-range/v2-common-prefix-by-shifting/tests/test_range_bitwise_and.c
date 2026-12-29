#include "range_bitwise_and.h"
#include "test.h"

TEST(ands) {
    CHECK_INT(4, range_bitwise_and(5, 7));
    CHECK_INT(0, range_bitwise_and(0, 0));
    CHECK_INT(0, range_bitwise_and(1, 2147483647));
    CHECK_INT(12, range_bitwise_and(12, 15));
    CHECK_INT(6, range_bitwise_and(6, 6));
}

int main(void) {
    RUN(ands);
    return test_failures != 0;
}
