#include "divisible_digit_product.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(10, smallest_number(10, 2));
    CHECK_INT(16, smallest_number(15, 3));
    CHECK_INT(20, smallest_number(11, 10));
    CHECK_INT(100, smallest_number(100, 7));
    CHECK_INT(7, smallest_number(1, 7));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
