#include "largest_sum_subsequence.h"
#include "test.h"

static void check(int sum, const int *nums, int n, int k) {
    int out[4], at = 0, total = 0;
    max_subsequence(nums, n, k, out);
    for (int i = 0; i < n; i++) {
        if (at < k && out[at] == nums[i]) total += out[at++];
    }
    CHECK_INT(k, at);
    CHECK_INT(sum, total);
}

TEST(examples) {
    check(6, INTS(2, 1, 3, 3), 2);
    check(6, INTS(-1, -2, 3, 4), 3);
    check(7, INTS(3, 4, 3, 3), 2);
    check(-1, INTS(-1), 1);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
