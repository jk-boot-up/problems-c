#include "advantage_shuffle.h"
#include "util.h"
#include "test.h"

static void check(int wins, const int *a, const int *b, int n) {
    int out[8], count = 0, *x = copy_ints(a, n);
    advantage_count(a, b, n, out);
    for (int i = 0; i < n; i++) count += out[i] > b[i];
    CHECK_INT(wins, count);
    sort_ints(x, n);
    sort_ints(out, n);
    for (int i = 0; i < n; i++) CHECK_INT(x[i], out[i]);
    free(x);
}

TEST(examples) {
    check(4, (int[]){2, 7, 11, 15}, INTS(1, 10, 4, 11));
    check(3, (int[]){12, 24, 8, 32}, INTS(13, 25, 32, 11));
    check(0, (int[]){1, 1}, INTS(1, 1));
    check(2, (int[]){2, 0, 4, 1, 2}, INTS(9, 3, 0, 9, 9));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
