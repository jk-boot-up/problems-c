#include "equal_divisible_pairs.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, count_pairs(INTS(3, 1, 2, 2, 2, 1, 3), 2));
    CHECK_INT(0, count_pairs(INTS(1, 2, 3, 4), 1));
    CHECK_INT(6, count_pairs(INTS(5, 5, 5, 5), 1));
    CHECK_INT(15, count_pairs(INTS(7, 7, 7, 7, 7, 7, 7, 7), 6));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
