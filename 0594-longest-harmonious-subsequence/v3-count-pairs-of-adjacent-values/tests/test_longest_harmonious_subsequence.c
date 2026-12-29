#include "longest_harmonious_subsequence.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, find_lhs(INTS(1, 3, 2, 2, 5, 2, 3, 7)));
    CHECK_INT(2, find_lhs(INTS(1, 2, 3, 4)));
    CHECK_INT(0, find_lhs(INTS(1, 1, 1, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
