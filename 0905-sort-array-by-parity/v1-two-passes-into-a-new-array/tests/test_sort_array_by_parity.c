#include "sort_array_by_parity.h"
#include "util.h"
#include "test.h"

static void check(const int *nums, int n) {
    int *out = copy_ints(nums, n), *sorted = copy_ints(nums, n);
    sort_array_by_parity(out, n);
    for (int i = 1; i < n; i++) CHECK(out[i - 1] % 2 <= out[i] % 2);
    sort_ints(out, n);
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) CHECK_INT(sorted[i], out[i]);
    free(out);
    free(sorted);
}

TEST(examples) {
    check(INTS(3, 1, 2, 4));
    check(INTS(0));
    check(INTS(1, 3, 5));
    check(INTS(2, 7, 0, 9, 9, 4));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
