#include "sum_zero.h"
#include "util.h"
#include "test.h"

TEST(valid) {
    int sizes[] = {1, 2, 3, 5, 10, 1000}, a[1000];
    for (int s = 0; s < 6; s++) {
        int n = sizes[s];
        long long sum = 0;
        sum_zero(n, a);
        sort_ints(a, n);
        for (int i = 0; i < n; i++) {
            sum += a[i];
            CHECK(i == 0 || a[i] != a[i - 1]);
        }
        CHECK_INT(0, sum);
    }
}

int main(void) {
    RUN(valid);
    return test_failures != 0;
}
