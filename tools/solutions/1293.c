//// h
/*
 * Cells are 0 (free) or 1 (obstacle); up to k obstacles can be removed on the way. Returns the fewest steps from the upper
 * left to the lower right cell, or -1.
 */
int shortest_path(int m, int n, int grid[m][n], int k);
//// v1
static const int DIRS[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};

int shortest_path(int m, int n, int grid[m][n], int k) {
    int layers = k + 1, states = m * n * layers, tail = 0, result = -1; /* state: (r * n + c) * layers + used */
    int *queue = xmalloc((size_t)states * sizeof *queue), *steps = xmalloc((size_t)states * sizeof *steps);
    for (int i = 0; i < states; i++) steps[i] = -1; /* not visited */
    steps[0] = 0;
    queue[tail++] = 0;
    for (int head = 0; head < tail; head++) {
        int state = queue[head], cell = state / layers;
        if (cell == m * n - 1) {
            result = steps[state];
            break;
        }
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || c < 0 || r == m || c == n) continue;
            int used = state % layers + grid[r][c], next = (r * n + c) * layers + used;
            if (used > k || steps[next] >= 0) continue;
            steps[next] = steps[state] + 1;
            queue[tail++] = next;
        }
    }
    free(queue);
    free(steps);
    return result;
}
//// v2
static const int DIRS[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};

int shortest_path(int m, int n, int grid[m][n], int k) {
    if (k >= m + n - 3) return m + n - 2;
    int *best = xmalloc((size_t)(m * n) * sizeof *best), result = -1; /* most removals left on a visit, or -1 */
    for (int i = 0; i < m * n; i++) best[i] = -1;
    best[0] = k;
    Vec level = {0}; /* pairs of cell r * n + c and removals left */
    vec_push(&level, 0);
    vec_push(&level, k);
    for (int steps = 0; level.len > 0 && result < 0; steps++) {
        Vec next = {0};
        for (int i = 0; i < level.len; i += 2) {
            int cell = level.data[i];
            if (cell == m * n - 1) result = steps;
            for (int d = 0; d < 4; d++) {
                int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
                if (r < 0 || c < 0 || r == m || c == n) continue;
                int left = level.data[i + 1] - grid[r][c];
                if (left <= best[r * n + c]) continue;
                best[r * n + c] = left;
                vec_push(&next, r * n + c);
                vec_push(&next, left);
            }
        }
        vec_free(&level);
        level = next;
    }
    vec_free(&level);
    free(best);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(6, shortest_path(GRID(3, {0, 0, 0}, {1, 1, 0}, {0, 0, 0}, {0, 1, 1}, {0, 0, 0}), 1));
    CHECK_INT(-1, shortest_path(GRID(3, {0, 1, 1}, {1, 1, 1}, {1, 0, 0}), 1));
    CHECK_INT(0, shortest_path(GRID(1, {0}), 1));
    CHECK_INT(10, shortest_path(GRID(3, {0, 0, 0}, {1, 1, 0}, {0, 0, 0}, {0, 1, 1}, {0, 0, 0}), 0));
}
