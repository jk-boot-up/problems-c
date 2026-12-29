#include "sliding_window_median.h"
#include "util.h"
#include "test.h"

static void check(const double *expected, const int *nums, int n, int k) {
    double medians[16];
    median_sliding_window(nums, n, k, medians);
    for (int i = 0; i <= n - k; i++) CHECK_NEAR(expected[i], medians[i]);
}

TEST(examples) {
    check((double[]){1, -1, -1, 3, 5, 6}, INTS(1, 3, -1, -3, 5, 3, 6, 7), 3);
    check((double[]){2, 3, 3, 3, 2, 3, 2}, INTS(1, 2, 3, 4, 2, 3, 1, 4, 2), 3);
    check((double[]){2147483647.0}, INTS(2147483647, 2147483647), 2);
    check((double[]){1.5, 2.5, 3.5}, INTS(1, 2, 3, 4), 2);
    check((double[]){5, 1, 9}, INTS(5, 1, 9), 1);
}

TEST(matches_sorting) {
    int nums[400], window[9];
    double medians[400];
    unsigned seed = 11;
    for (int i = 0; i < 400; i++) {
        seed = seed * 1103515245u + 12345u;
        nums[i] = (int)(seed / 65536 % 40) - 20;
    }
    for (int k = 1; k <= 9; k++) {
        median_sliding_window(nums, 400, k, medians);
        for (int i = 0; i + k <= 400; i++) {
            memcpy(window, nums + i, (size_t)k * sizeof *window);
            sort_ints(window, k);
            CHECK_NEAR((window[(k - 1) / 2] + window[k / 2]) / 2.0, medians[i]);
        }
    }
}

int main(void) {
    RUN(examples);
    RUN(matches_sorting);
    return test_failures != 0;
}
