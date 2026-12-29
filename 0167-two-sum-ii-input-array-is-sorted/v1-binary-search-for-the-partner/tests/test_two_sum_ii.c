#include "two_sum_ii.h"
#include "test.h"

TEST(example1) {
    int out[2];
    two_sum(INTS(2, 7, 11, 15), 9, out);
    CHECK_ARR(out, 2, 1, 2);
}

TEST(example2) {
    int out[2];
    two_sum(INTS(2, 3, 4), 6, out);
    CHECK_ARR(out, 2, 1, 3);
}

TEST(negatives) {
    int out[2];
    two_sum(INTS(-1, 0), -1, out);
    CHECK_ARR(out, 2, 1, 2);
}

int main(void) {
    RUN(example1);
    RUN(example2);
    RUN(negatives);
    return test_failures != 0;
}
