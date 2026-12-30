//// h
/* Returns the number of groups of '1' cells that touch at their sides. Rows are strings; the grid is overwritten. */
int num_islands(int m, int n, char grid[m][n + 1]);
//// v1
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int num_islands(int m, int n, char grid[m][n + 1]) {
    int islands = 0;
    for (int start = 0; start < m * n; start++) {
        if (grid[start / n][start % n] != '1') continue;
        islands++;
        Vec frontier = {0}; /* cell (r, c) is stored as r * n + c */
        vec_push(&frontier, start);
        grid[start / n][start % n] = '0';
        while (frontier.len > 0) {
            Vec next = {0};
            for (int i = 0; i < frontier.len; i++) {
                for (int d = 0; d < 4; d++) {
                    int r = frontier.data[i] / n + DIRS[d][0], c = frontier.data[i] % n + DIRS[d][1];
                    if (r < 0 || c < 0 || r == m || c == n || grid[r][c] != '1') continue;
                    grid[r][c] = '0';
                    vec_push(&next, r * n + c);
                }
            }
            vec_free(&frontier);
            frontier = next;
        }
        vec_free(&frontier);
    }
    return islands;
}
//// v2
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int num_islands(int m, int n, char grid[m][n + 1]) {
    int islands = 0;
    int *stack = xmalloc((size_t)(m * n) * sizeof *stack); /* cell (r, c) is stored as r * n + c */
    for (int start = 0; start < m * n; start++) {
        if (grid[start / n][start % n] != '1') continue;
        islands++;
        int top = 0;
        stack[top++] = start;
        grid[start / n][start % n] = '0';
        while (top > 0) {
            int cell = stack[--top];
            for (int d = 0; d < 4; d++) {
                int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
                if (r >= 0 && r < m && c >= 0 && c < n && grid[r][c] == '1') {
                    grid[r][c] = '0';
                    stack[top++] = r * n + c;
                }
            }
        }
    }
    free(stack);
    return islands;
}
//// test
TEST(one_island) {
    CHECK_INT(1, num_islands(CGRID(5, "11110", "11010", "11000", "00000")));
}

TEST(three_islands) {
    CHECK_INT(3, num_islands(CGRID(5, "11000", "11000", "00100", "00011")));
}

TEST(no_land) {
    CHECK_INT(0, num_islands(CGRID(3, "000")));
}
