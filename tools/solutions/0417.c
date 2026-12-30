//// h
/*
 * Water flows to neighbours that are not higher. Returns the cells [row, column] from which it reaches both the top or left
 * edge and the bottom or right edge. The caller frees them.
 */
Vec2 pacific_atlantic(int m, int n, int heights[m][n]);
//// v1
static const int DIRS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

/* Returns the oceans that can be reached: 1 for the Pacific, 2 for the Atlantic, 3 for both. */
static int flow(int m, int n, int h[m][n], int r, int c, bool seen[m][n]) {
    seen[r][c] = true;
    int oceans = r == 0 || c == 0 ? 1 : 0;
    if (r == m - 1 || c == n - 1) oceans |= 2;
    for (int d = 0; d < 4; d++) {
        int a = r + DIRS[d][0], b = c + DIRS[d][1];
        if (a < 0 || b < 0 || a == m || b == n || seen[a][b] || h[a][b] > h[r][c]) continue;
        oceans |= flow(m, n, h, a, b, seen);
    }
    return oceans;
}

Vec2 pacific_atlantic(int m, int n, int heights[m][n]) {
    Vec2 out = {0};
    bool (*seen)[n] = xmalloc((size_t)m * sizeof *seen);
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            memset(seen, 0, (size_t)m * sizeof *seen);
            if (flow(m, n, heights, r, c, seen) == 3) vec2_push(&out, vec_copy((int[]){r, c}, 2));
        }
    }
    free(seen);
    return out;
}
//// v2
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

/* Marks the cells from which water reaches one ocean, walking uphill from its shore: one row and one column. */
static bool *reach(int m, int n, int h[m][n], int shore_row, int shore_column) {
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue); /* cells as r * n + c */
    int head = 0, tail = 0;
    for (int i = 0; i < m * n; i++) {
        if (i / n != shore_row && i % n != shore_column) continue;
        seen[i] = true;
        queue[tail++] = i;
    }
    while (head < tail) {
        int row = queue[head] / n, column = queue[head] % n;
        head++;
        for (int d = 0; d < 4; d++) {
            int r = row + DIRS[d][0], c = column + DIRS[d][1];
            if (r < 0 || r >= m || c < 0 || c >= n || seen[r * n + c] || h[r][c] < h[row][column]) continue;
            seen[r * n + c] = true;
            queue[tail++] = r * n + c;
        }
    }
    free(queue);
    return seen;
}

Vec2 pacific_atlantic(int m, int n, int heights[m][n]) {
    Vec2 out = {0};
    bool *pacific = reach(m, n, heights, 0, 0), *atlantic = reach(m, n, heights, m - 1, n - 1);
    for (int i = 0; i < m * n; i++) {
        if (pacific[i] && atlantic[i]) vec2_push(&out, vec_copy((int[]){i / n, i % n}, 2));
    }
    free(pacific);
    free(atlantic);
    return out;
}
//// test
TEST(example) {
    CHECK_VEC2("[[0,4],[1,3],[1,4],[2,2],[3,0],[3,1],[4,0]]",
               pacific_atlantic(GRID(5, {1, 2, 2, 3, 5}, {3, 2, 3, 4, 4}, {2, 4, 5, 3, 1}, {6, 7, 1, 4, 5}, {5, 1, 1, 2, 4})));
}

TEST(single) {
    CHECK_VEC2("[[0,0]]", pacific_atlantic(GRID(1, {1})));
}
