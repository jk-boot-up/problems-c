#include "alternating_digits.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, alternate_digit_sum(521));
    CHECK_INT(1, alternate_digit_sum(111));
    CHECK_INT(0, alternate_digit_sum(886996));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
