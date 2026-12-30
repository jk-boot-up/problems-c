//// h
/*
 * Both images are n x n cells of 0 and 1. The first one is moved in any direction, without turning it. Returns the largest
 * number of ones that lie on ones.
 */
int largest_overlap(int n, int img1[n][n], int img2[n][n]);
//// v1
int largest_overlap(int n, int img1[n][n], int img2[n][n]) {
    int best = 0;
    for (int dy = -n + 1; dy < n; dy++) {
        for (int dx = -n + 1; dx < n; dx++) {
            int overlap = 0;
            for (int r = imax(0, -dy); r < imin(n, n - dy); r++) {
                for (int c = imax(0, -dx); c < imin(n, n - dx); c++) overlap += img1[r][c] & img2[r + dy][c + dx];
            }
            best = imax(best, overlap);
        }
    }
    return best;
}
//// v2
/* Returns the ones as row * n + column. */
static Vec ones(int n, int image[n][n]) {
    Vec cells = {0};
    for (int i = 0; i < n * n; i++) {
        if (image[i / n][i % n] == 1) vec_push(&cells, i);
    }
    return cells;
}

int largest_overlap(int n, int img1[n][n], int img2[n][n]) {
    Vec a = ones(n, img1), b = ones(n, img2);
    int (*count)[2 * n] = xcalloc(2 * (size_t)n, sizeof *count), best = 0; /* by the difference vector, plus n */
    for (int i = 0; i < a.len; i++) {
        for (int j = 0; j < b.len; j++) {
            int p = a.data[i], q = b.data[j];
            best = imax(best, ++count[q / n - p / n + n][q % n - p % n + n]);
        }
    }
    vec_free(&a);
    vec_free(&b);
    free(count);
    return best;
}
//// v3
/* Returns each row as a number with one bit per cell. The caller frees them. */
static unsigned *rows(int n, int image[n][n]) {
    unsigned *rows = xcalloc((size_t)n, sizeof *rows);
    for (int i = 0; i < n * n; i++) rows[i / n] = rows[i / n] << 1 | (unsigned)image[i / n][i % n];
    return rows;
}

int largest_overlap(int n, int img1[n][n], int img2[n][n]) {
    unsigned *a = rows(n, img1), *b = rows(n, img2), mask = (1u << n) - 1;
    int best = 0;
    for (int dy = -n + 1; dy < n; dy++) {
        for (int dx = -n + 1; dx < n; dx++) {
            int overlap = 0;
            for (int r = imax(0, -dy); r < imin(n, n - dy); r++) {
                unsigned shifted = dx < 0 ? a[r] << -dx & mask : a[r] >> dx;
                overlap += __builtin_popcount(shifted & b[r + dy]);
            }
            best = imax(best, overlap);
        }
    }
    free(a);
    free(b);
    return best;
}
//// sub
with AND and `bitCount`. => with AND and `__builtin_popcount`.
//// test
TEST(examples) {
    int a[][3] = {{1, 1, 0}, {0, 1, 0}, {0, 1, 0}}, b[][3] = {{0, 0, 0}, {0, 1, 1}, {0, 0, 1}};
    int c[][1] = {{1}}, d[][1] = {{0}};
    int e[][3] = {{1, 0, 0}, {0, 0, 0}, {0, 1, 0}}, f[][3] = {{0, 1, 0}, {0, 0, 0}, {0, 0, 1}};
    CHECK_INT(3, largest_overlap(3, a, b));
    CHECK_INT(1, largest_overlap(1, c, c));
    CHECK_INT(0, largest_overlap(1, d, d));
    CHECK_INT(2, largest_overlap(3, e, f));
}
