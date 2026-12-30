//// h
/* Returns the size of the largest group of ones that touch side by side. The grid may be changed. */
int max_area_of_island(int m, int n, int grid[m][n]);
//// v1
static const int DIRS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

int max_area_of_island(int m, int n, int grid[m][n]) {
    int best = 0;
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue);
    for (int start = 0; start < m * n; start++) {
        if (grid[start / n][start % n] == 0 || seen[start]) continue;
        int head = 0, tail = 0;
        seen[start] = true;
        queue[tail++] = start;
        while (head < tail) {
            int cell = queue[head++];
            for (int d = 0; d < 4; d++) {
                int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
                if (r < 0 || c < 0 || r == m || c == n || grid[r][c] == 0 || seen[r * n + c]) continue;
                seen[r * n + c] = true;
                queue[tail++] = r * n + c;
            }
        }
        best = imax(best, tail); /* every cell of the island was in the queue once */
    }
    free(seen);
    free(queue);
    return best;
}
//// v2
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int max_area_of_island(int m, int n, int grid[m][n]) {
    int best = 0;
    int *stack = xmalloc((size_t)(m * n) * sizeof *stack);
    for (int start = 0; start < m * n; start++) {
        if (grid[start / n][start % n] != 1) continue;
        int area = 0, size = 0;
        stack[size++] = start;
        grid[start / n][start % n] = 0; /* sink the land we have seen */
        while (size > 0) {
            int cell = stack[--size];
            area++;
            for (int d = 0; d < 4; d++) {
                int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
                if (r < 0 || r >= m || c < 0 || c >= n || grid[r][c] != 1) continue;
                grid[r][c] = 0;
                stack[size++] = r * n + c;
            }
        }
        best = imax(best, area);
    }
    free(stack);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(5, max_area_of_island(GRID(5, {0, 0, 1, 0, 0}, {0, 1, 1, 0, 1}, {0, 0, 0, 1, 1}, {1, 1, 0, 1, 1})));
    CHECK_INT(0, max_area_of_island(GRID(3, {0, 0, 0})));
}
