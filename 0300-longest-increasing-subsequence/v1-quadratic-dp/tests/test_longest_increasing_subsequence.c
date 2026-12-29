#include "longest_increasing_subsequence.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, length_of_lis(INTS(10, 9, 2, 5, 3, 7, 101, 18)));
    CHECK_INT(4, length_of_lis(INTS(0, 1, 0, 3, 2, 3)));
    CHECK_INT(1, length_of_lis(INTS(7, 7, 7, 7)));
}

TEST(decreasing) {
    CHECK_INT(1, length_of_lis(INTS(5, 4, 3, 2, 1)));
}

int main(void) {
    RUN(examples);
    RUN(decreasing);
    return test_failures != 0;
}
