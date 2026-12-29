#include "window_x_sum.h"
#include "test.h"

TEST(examples) {
    int out[5];
    find_x_sum(INTS(1, 1, 2, 2, 3, 4, 2, 3), 6, 2, out);
    CHECK_ARR(out, 3, 6, 10, 12);
    find_x_sum(INTS(3, 8, 7, 8, 7, 5), 2, 2, out);
    CHECK_ARR(out, 5, 11, 15, 15, 15, 12);
    find_x_sum(INTS(5), 1, 1, out);
    CHECK_ARR(out, 1, 5);
    find_x_sum(INTS(2, 2, 1, 3, 5), 3, 1, out);
    CHECK_ARR(out, 3, 4, 3, 5);
}

TEST(matches_counting) {
    enum { N = 50, X = 3 };
    int nums[N], out[N];
    unsigned seed = 3;
    for (int i = 0; i < N; i++) {
        seed = seed * 1103515245u + 12345u;
        nums[i] = 1 + (int)(seed / 65536 % 8);
    }
    for (int k = X; k <= N; k++) {
        find_x_sum(nums, N, k, X, out);
        for (int start = 0; start + k <= N; start++) {
            int count[9] = {0}, sum = 0;
            for (int i = start; i < start + k; i++) count[nums[i]]++;
            for (int v = 1; v <= 8; v++) {
                int better = 0;
                for (int u = 1; u <= 8; u++) better += count[u] > count[v] || (count[u] == count[v] && u > v);
                if (better < X) sum += v * count[v];
            }
            CHECK_INT(sum, out[start]);
        }
    }
}

int main(void) {
    RUN(examples);
    RUN(matches_counting);
    return test_failures != 0;
}
