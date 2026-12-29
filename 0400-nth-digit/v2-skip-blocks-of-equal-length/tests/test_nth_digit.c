#include "nth_digit.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, find_nth_digit(3));
    CHECK_INT(0, find_nth_digit(11));
    CHECK_INT(9, find_nth_digit(9));
    CHECK_INT(1, find_nth_digit(1000000));
    CHECK_INT(2, find_nth_digit(2147483647));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
