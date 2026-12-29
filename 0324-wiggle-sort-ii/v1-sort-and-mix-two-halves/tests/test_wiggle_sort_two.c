#include "wiggle_sort_two.h"
#include "util.h"
#include "test.h"

static void check(const int *nums, int n) {
    int *out = copy_ints(nums, n), *sorted = copy_ints(nums, n);
    wiggle_sort(out, n);
    for (int i = 1; i < n; i++) CHECK(i % 2 == 1 ? out[i - 1] < out[i] : out[i - 1] > out[i]);
    sort_ints(out, n);
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) CHECK_INT(sorted[i], out[i]);
    free(out);
    free(sorted);
}

TEST(examples) {
    check(INTS(1, 5, 1, 1, 6, 4));
    check(INTS(1, 3, 2, 2, 3, 1));
    check(INTS(4, 5, 5, 6));
    check(INTS(1));
    check(INTS(1, 1, 2, 1, 2, 2, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
