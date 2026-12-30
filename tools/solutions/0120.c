//// h
/* Row i of the triangle has i + 1 values. Returns the smallest sum on a path from the top to the last of the n rows. */
int minimum_total(int *const *triangle, int n);
//// v1
static int best(int *const *triangle, int n, int row, int i) {
    if (row == n) return 0;
    return triangle[row][i] + imin(best(triangle, n, row + 1, i), best(triangle, n, row + 1, i + 1));
}

int minimum_total(int *const *triangle, int n) {
    return best(triangle, n, 0, 0);
}
//// v2
int minimum_total(int *const *triangle, int n) {
    int *best = xcalloc((size_t)n + 1, sizeof *best);
    for (int i = n - 1; i >= 0; i--) {
        for (int j = 0; j <= i; j++) {
            best[j] = triangle[i][j] + imin(best[j], best[j + 1]);
        }
    }
    int total = best[0];
    free(best);
    return total;
}
//// test
TEST(example) {
    int *triangle[] = {(int[]){2}, (int[]){3, 4}, (int[]){6, 5, 7}, (int[]){4, 1, 8, 3}};
    CHECK_INT(11, minimum_total(triangle, 4));
}

TEST(single) {
    int *triangle[] = {(int[]){-10}};
    CHECK_INT(-10, minimum_total(triangle, 1));
}
