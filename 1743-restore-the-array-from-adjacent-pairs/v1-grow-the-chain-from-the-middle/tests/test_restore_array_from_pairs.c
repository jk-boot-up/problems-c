#include "restore_array_from_pairs.h"
#include "util.h"
#include "test.h"

static void check(const int *expected, int n) {
    int pairs[8][2], out[8];
    unsigned seed = 7;
    for (int i = 1; i < n; i++) {
        pairs[i - 1][0] = expected[i - i % 2];
        pairs[i - 1][1] = expected[i - 1 + i % 2];
    }
    for (int i = n - 2; i > 0; i--) { /* shuffle */
        seed = seed * 1103515245u + 12345u;
        int j = (int)(seed / 65536 % (unsigned)(i + 1));
        swap_int(&pairs[i][0], &pairs[j][0]);
        swap_int(&pairs[i][1], &pairs[j][1]);
    }
    restore_array(pairs, n - 1, out);
    bool reversed = out[0] != expected[0];
    for (int i = 0; i < n; i++) CHECK_INT(expected[i], out[reversed ? n - 1 - i : i]);
}

TEST(examples) {
    check(INTS(1, 2, 3, 4));
    check(INTS(-2, 4, 1, -3));
    check(INTS(100000, -100000));
    check(INTS(5, 9, -1, 0, 7, 3, 12));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
