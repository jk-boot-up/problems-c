#include "single_number_iii.h"
#include "util.h"
#include "test.h"

/* Checks the result in ascending order. */
static void check(const int *nums, int n, int small, int large) {
    int out[2];
    single_number(nums, n, out);
    sort_ints(out, 2);
    CHECK_ARR(out, 2, small, large);
}

TEST(examples) {
    check(INTS(1, 2, 1, 3, 2, 5), 3, 5);
    check(INTS(-1, 0), -1, 0);
    check(INTS(0, 1), 0, 1);
    check(INTS(7, 4, INT_MIN, 4), INT_MIN, 7);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
