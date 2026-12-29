#include "three_digit_even.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(12, total_numbers(INTS(1, 2, 3, 4)));
    CHECK_INT(2, total_numbers(INTS(0, 2, 2)));
    CHECK_INT(1, total_numbers(INTS(6, 6, 6)));
    CHECK_INT(0, total_numbers(INTS(1, 3, 5)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
