#include "count_smaller.h"
#include "test.h"

TEST(examples) {
    int out[4];
    count_smaller(INTS(5, 2, 6, 1), out);
    CHECK_ARR(out, 4, 2, 1, 1, 0);
    count_smaller(INTS(-1), out);
    CHECK_ARR(out, 1, 0);
    count_smaller(INTS(-1, -1), out);
    CHECK_ARR(out, 2, 0, 0);
    count_smaller(INTS(2, 0, 1), out);
    CHECK_ARR(out, 3, 2, 0, 0);
}

TEST(matches_brute_force) {
    enum { N = 300 };
    int a[N], out[N];
    unsigned seed = 3;
    for (int i = 0; i < N; i++) {
        seed = seed * 1103515245u + 12345u;
        a[i] = (int)(seed / 65536 % 41) - 20;
    }
    count_smaller(a, N, out);
    for (int i = 0; i < N; i++) {
        int count = 0;
        for (int j = i + 1; j < N; j++) count += a[j] < a[i];
        CHECK_INT(count, out[i]);
    }
}

int main(void) {
    RUN(examples);
    RUN(matches_brute_force);
    return test_failures != 0;
}
