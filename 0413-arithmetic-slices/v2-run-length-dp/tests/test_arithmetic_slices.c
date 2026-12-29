#include "arithmetic_slices.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, number_of_arithmetic_slices(INTS(1, 2, 3, 4)));
    CHECK_INT(0, number_of_arithmetic_slices(INTS(1)));
    CHECK_INT(2, number_of_arithmetic_slices(INTS(1, 2, 3, 8, 9, 10)));
    CHECK_INT(6, number_of_arithmetic_slices(INTS(1, 3, 5, 7, 9)));
    CHECK_INT(1, number_of_arithmetic_slices(INTS(7, 7, 7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
