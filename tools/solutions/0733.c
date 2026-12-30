//// h
/* Gives the new color to the cell (sr, sc) and to all cells of the same color that are joined with it. */
void flood_fill(int m, int n, int image[m][n], int sr, int sc, int color);
//// v1
static void fill(int m, int n, int image[m][n], int r, int c, int old, int color) {
    if (r < 0 || c < 0 || r == m || c == n || image[r][c] != old) return;
    image[r][c] = color;
    fill(m, n, image, r - 1, c, old, color);
    fill(m, n, image, r + 1, c, old, color);
    fill(m, n, image, r, c - 1, old, color);
    fill(m, n, image, r, c + 1, old, color);
}

void flood_fill(int m, int n, int image[m][n], int sr, int sc, int color) {
    if (image[sr][sc] != color) fill(m, n, image, sr, sc, image[sr][sc], color);
}
//// v2
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

void flood_fill(int m, int n, int image[m][n], int sr, int sc, int color) {
    int old = image[sr][sc], size = 0;
    if (old == color) return;
    int *stack = xmalloc((size_t)(m * n) * sizeof *stack);
    image[sr][sc] = color;
    stack[size++] = sr * n + sc;
    while (size > 0) {
        int cell = stack[--size];
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || r >= m || c < 0 || c >= n || image[r][c] != old) continue;
            image[r][c] = color;
            stack[size++] = r * n + c;
        }
    }
    free(stack);
}
//// test
TEST(examples) {
    int one[3][3] = {{1, 1, 1}, {1, 1, 0}, {1, 0, 1}}, two[2][3] = {{0}};
    flood_fill(3, 3, one, 1, 1, 2);
    CHECK_GRID(one, 2, 2, 2, 2, 2, 0, 2, 0, 1);
    flood_fill(2, 3, two, 0, 0, 0);
    CHECK_GRID(two, 0, 0, 0, 0, 0, 0);
}
