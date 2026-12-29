#include "count_black_blocks.h"
#include "test.h"

static void check(const int *expected, int m, int n, int (*cells)[2], int count) {
    long long blocks[5];
    count_black_blocks(m, n, cells, count, blocks);
    for (int i = 0; i < 5; i++) CHECK_INT(expected[i], blocks[i]);
}

TEST(examples) {
    check((int[]){3, 1, 0, 0, 0}, 3, 3, ROWS(2, {0, 0}));
    check((int[]){0, 2, 2, 0, 0}, 3, 3, ROWS(2, {0, 0}, {1, 1}, {0, 2}));
    check((int[]){0, 0, 0, 0, 1}, 2, 2, ROWS(2, {0, 0}, {1, 1}, {0, 1}, {1, 0}));
    check((int[]){12, 0, 0, 0, 0}, 4, 5, NULL, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
