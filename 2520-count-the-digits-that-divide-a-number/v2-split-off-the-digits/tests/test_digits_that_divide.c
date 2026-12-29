#include "digits_that_divide.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, count_digits(7));
    CHECK_INT(2, count_digits(121));
    CHECK_INT(4, count_digits(1248));
    CHECK_INT(0, count_digits(757));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
