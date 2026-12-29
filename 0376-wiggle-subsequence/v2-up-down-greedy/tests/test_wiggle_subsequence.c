#include "wiggle_subsequence.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, wiggle_max_length(INTS(1, 7, 4, 9, 2, 5)));
    CHECK_INT(7, wiggle_max_length(INTS(1, 17, 5, 10, 13, 15, 10, 5, 16, 8)));
    CHECK_INT(2, wiggle_max_length(INTS(1, 2, 3, 4, 5, 6, 7, 8, 9)));
    CHECK_INT(1, wiggle_max_length(INTS(0, 0)));
    CHECK_INT(1, wiggle_max_length(INTS(5)));
    CHECK_INT(3, wiggle_max_length(INTS(3, 3, 3, 2, 5)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
