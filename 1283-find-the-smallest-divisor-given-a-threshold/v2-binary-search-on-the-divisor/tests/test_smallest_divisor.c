#include "smallest_divisor.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, smallest_divisor(INTS(1, 2, 5, 9), 6));
    CHECK_INT(44, smallest_divisor(INTS(44, 22, 33, 11, 1), 5));
    CHECK_INT(1, smallest_divisor(INTS(21212, 10101, 12121), 1000000));
    CHECK_INT(3, smallest_divisor(INTS(2, 3, 5, 7, 11), 11));
    CHECK_INT(1000000, smallest_divisor(INTS(1000000), 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
