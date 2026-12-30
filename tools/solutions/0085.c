//// h
/* The rows are strings of '0' and '1'. Returns the area of the largest rectangle of ones. */
int maximal_rectangle(int m, int n, char matrix[m][n + 1]);
//// v1
int maximal_rectangle(int m, int n, char matrix[m][n + 1]) {
    int best = 0;
    int (*width)[n] = xcalloc((size_t)m, sizeof *width); /* number of ones that end at a cell */
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (matrix[r][c] == '0') continue;
            width[r][c] = c == 0 ? 1 : width[r][c - 1] + 1;
            int narrow = n;
            for (int top = r; top >= 0 && width[top][c] > 0; top--) {
                narrow = imin(narrow, width[top][c]);
                best = imax(best, narrow * (r - top + 1));
            }
        }
    }
    free(width);
    return best;
}
//// v2
/* Largest rectangle inside bars of width 1; stack has room for n + 1 indices. */
static int largest(const int *h, int n, int *stack) {
    int best = 0, size = 0;
    for (int i = 0; i <= n; i++) {
        int cur = i == n ? 0 : h[i];
        while (size > 0 && h[stack[size - 1]] > cur) {
            int height = h[stack[--size]];
            int left = size == 0 ? -1 : stack[size - 1];
            best = imax(best, height * (i - left - 1));
        }
        stack[size++] = i;
    }
    return best;
}

int maximal_rectangle(int m, int n, char matrix[m][n + 1]) {
    int best = 0;
    int *heights = xcalloc((size_t)n, sizeof *heights), *stack = xmalloc((size_t)(n + 1) * sizeof *stack);
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) heights[c] = matrix[r][c] == '1' ? heights[c] + 1 : 0;
        best = imax(best, largest(heights, n, stack));
    }
    free(heights);
    free(stack);
    return best;
}
//// test
TEST(example) {
    CHECK_INT(6, maximal_rectangle(CGRID(5, "10100", "10111", "11111", "10010")));
}

TEST(small) {
    CHECK_INT(0, maximal_rectangle(CGRID(1, "0")));
    CHECK_INT(1, maximal_rectangle(CGRID(1, "1")));
}
