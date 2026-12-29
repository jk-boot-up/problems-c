#include "equal_gcd_subsequences.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(10, subsequence_pair_count(INTS(1, 2, 3, 4)));
    CHECK_INT(2, subsequence_pair_count(INTS(10, 20, 30)));
    CHECK_INT(50, subsequence_pair_count(INTS(1, 1, 1, 1)));
    CHECK_INT(0, subsequence_pair_count(INTS(7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
