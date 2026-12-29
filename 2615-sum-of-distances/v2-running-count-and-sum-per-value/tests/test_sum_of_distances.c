#include "sum_of_distances.h"
#include "test.h"

static void check(const int *expected, const int *nums, int n) {
    long long out[8];
    distance(nums, n, out);
    for (int i = 0; i < n; i++) CHECK_INT(expected[i], out[i]);
}

TEST(examples) {
    check((int[]){5, 0, 3, 4, 0}, INTS(1, 3, 1, 1, 2));
    check((int[]){0, 0, 0}, INTS(0, 5, 3));
    check((int[]){3, 2, 3}, INTS(4, 4, 4));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
