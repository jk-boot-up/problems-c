#include "rotated_digits.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, rotated_digits(10));
    CHECK_INT(0, rotated_digits(1));
    CHECK_INT(1, rotated_digits(2));
    CHECK_INT(40, rotated_digits(100));
    CHECK_INT(247, rotated_digits(857));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
