#include "sort_an_array.h"
#include "util.h"
#include "test.h"

TEST(examples) {
    int one[] = {5, 2, 3, 1}, two[] = {5, 1, 1, 2, 0, 0};
    sort_array(one, 4);
    CHECK_ARR(one, 4, 1, 2, 3, 5);
    sort_array(two, 6);
    CHECK_ARR(two, 6, 0, 0, 1, 1, 2, 5);
}

TEST(random) {
    enum { N = 5000 };
    static int a[N], expected[N];
    unsigned seed = 5;
    for (int i = 0; i < N; i++) {
        seed = seed * 1103515245u + 12345u;
        a[i] = expected[i] = (int)(seed / 65536 % 100000) - 50000;
    }
    sort_ints(expected, N);
    sort_array(a, N);
    CHECK(memcmp(a, expected, sizeof a) == 0);
}

int main(void) {
    RUN(examples);
    RUN(random);
    return test_failures != 0;
}
