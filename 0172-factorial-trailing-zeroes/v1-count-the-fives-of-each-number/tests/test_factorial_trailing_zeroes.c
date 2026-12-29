#include "factorial_trailing_zeroes.h"
#include "test.h"

TEST(counts) {
    CHECK_INT(0, trailing_zeroes(3));
    CHECK_INT(1, trailing_zeroes(5));
    CHECK_INT(0, trailing_zeroes(0));
    CHECK_INT(6, trailing_zeroes(25));
    CHECK_INT(24, trailing_zeroes(100));
    CHECK_INT(2499, trailing_zeroes(10000));
}

int main(void) {
    RUN(counts);
    return test_failures != 0;
}
