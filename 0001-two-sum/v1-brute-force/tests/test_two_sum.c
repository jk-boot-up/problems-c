#include "two_sum.h"
#include "test.h"

TEST(example1) {
    int out[2];
    two_sum(INTS(2, 7, 11, 15), 9, out);
    CHECK_ARR(out, 2, 0, 1);
}

TEST(example2) {
    int out[2];
    two_sum(INTS(3, 2, 4), 6, out);
    CHECK_ARR(out, 2, 1, 2);
}

TEST(duplicates) {
    int out[2];
    two_sum(INTS(3, 3), 6, out);
    CHECK_ARR(out, 2, 0, 1);
}

int main(void) {
    RUN(example1);
    RUN(example2);
    RUN(duplicates);
    return test_failures != 0;
}
