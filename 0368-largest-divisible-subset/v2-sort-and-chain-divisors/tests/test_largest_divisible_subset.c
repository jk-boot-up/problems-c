#include "largest_divisible_subset.h"
#include "util.h"
#include "vec.h"
#include "test.h"

static void check(int size, const int *nums, int n) {
    Vec out = largest_divisible_subset(nums, n);
    CHECK_INT(size, out.len);
    sort_ints(out.data, out.len);
    for (int i = 0; i < out.len; i++) {
        bool found = false;
        for (int j = 0; j < n; j++) found |= nums[j] == out.data[i];
        CHECK(found);
        for (int j = 0; j < i; j++) CHECK(out.data[i] != out.data[j] && out.data[i] % out.data[j] == 0);
    }
    vec_free(&out);
}

TEST(examples) {
    check(2, INTS(1, 2, 3));
    check(4, INTS(1, 2, 4, 8));
    check(1, INTS(7));
    check(4, INTS(3, 4, 16, 8, 2));
    check(6, INTS(9, 18, 54, 90, 108, 180, 360, 540, 720));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
