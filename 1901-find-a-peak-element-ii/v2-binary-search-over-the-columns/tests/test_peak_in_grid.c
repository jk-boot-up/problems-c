#include "peak_in_grid.h"
#include "test.h"

static void check(int m, int n, int mat[m][n]) {
    int p[2];
    find_peak_grid(m, n, mat, p);
    int r = p[0], c = p[1], x = mat[r][c];
    CHECK(r == 0 || mat[r - 1][c] < x);
    CHECK(c == 0 || mat[r][c - 1] < x);
    CHECK(r == m - 1 || mat[r + 1][c] < x);
    CHECK(c == n - 1 || mat[r][c + 1] < x);
}

TEST(examples) {
    check(GRID(2, {1, 4}, {3, 2}));
    check(GRID(3, {10, 20, 15}, {21, 30, 14}, {7, 16, 32}));
    check(GRID(1, {5}));
    check(GRID(5, {1, 2, 3, 4, 5}, {2, 3, 4, 5, 6}));
    check(GRID(4, {9, 1, 2, 3}, {8, 7, 6, 4}, {1, 2, 5, 3}));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
