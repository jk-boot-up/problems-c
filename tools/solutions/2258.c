//// h
/*
 * Cells are 0 (grass), 1 (fire) or 2 (wall). You walk from the upper left to the lower right cell while the fire spreads to
 * all neighbours each minute; it may reach the goal in the same minute as you, but no other cell. Returns how many minutes
 * you can wait before you start, -1 if you cannot escape, or 1,000,000,000 if there is no limit. m and n are at least 2.
 */
int maximum_minutes(int m, int n, int grid[m][n]);
//// v1
static const int DIRS[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};

/* Writes the minute at which the fire reaches each cell to fire, or INT_MAX. */
static void spread(int m, int n, int grid[m][n], int fire[m][n], int *queue) {
    int tail = 0; /* the queue holds cells as r * n + c */
    for (int i = 0; i < m * n; i++) {
        bool burns = grid[i / n][i % n] == 1;
        fire[i / n][i % n] = burns ? 0 : INT_MAX;
        if (burns) queue[tail++] = i;
    }
    for (int head = 0; head < tail; head++) {
        int row = queue[head] / n, col = queue[head] % n;
        for (int d = 0; d < 4; d++) {
            int r = row + DIRS[d][0], c = col + DIRS[d][1];
            if (r < 0 || c < 0 || r == m || c == n || grid[r][c] != 0 || fire[r][c] != INT_MAX) continue;
            fire[r][c] = fire[row][col] + 1;
            queue[tail++] = r * n + c;
        }
    }
}

/* Returns whether you reach the goal after waiting; time and queue have room for all cells. */
static bool arrives(int m, int n, int grid[m][n], int fire[m][n], int wait, int time[m][n], int *queue) {
    int tail = 0;
    for (int i = 0; i < m * n; i++) time[i / n][i % n] = -1; /* not visited */
    time[0][0] = wait;
    queue[tail++] = 0;
    for (int head = 0; head < tail; head++) {
        int row = queue[head] / n, col = queue[head] % n, now = time[row][col] + 1;
        for (int d = 0; d < 4; d++) {
            int r = row + DIRS[d][0], c = col + DIRS[d][1];
            if (r < 0 || c < 0 || r == m || c == n || grid[r][c] != 0 || time[r][c] >= 0) continue;
            if (r == m - 1 && c == n - 1 && now <= fire[r][c]) return true;
            if (now >= fire[r][c]) continue;
            time[r][c] = now;
            queue[tail++] = r * n + c;
        }
    }
    return false;
}

int maximum_minutes(int m, int n, int grid[m][n]) {
    int cells = m * n, result = 1000000000;
    int (*fire)[n] = xmalloc((size_t)m * sizeof *fire), (*time)[n] = xmalloc((size_t)m * sizeof *time);
    int *queue = xmalloc((size_t)cells * sizeof *queue);
    spread(m, n, grid, fire, queue);
    if (!arrives(m, n, grid, fire, cells, time, queue)) {
        int lo = -1, hi = cells - 1;
        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;
            if (arrives(m, n, grid, fire, mid, time, queue)) lo = mid; else hi = mid - 1;
        }
        result = lo;
    }
    free(fire);
    free(time);
    free(queue);
    return result;
}
//// v2
static const int DIRS[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};

/* Writes the minute at which the fire, or the person, reaches each cell to time, or -1. */
static void measure(int m, int n, int grid[m][n], bool fire, int time[m][n]) {
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue), tail = 0; /* cells as r * n + c */
    for (int i = 0; i < m * n; i++) {
        bool start = fire ? grid[i / n][i % n] == 1 : i == 0;
        time[i / n][i % n] = start ? 0 : -1;
        if (start) queue[tail++] = i;
    }
    for (int head = 0; head < tail; head++) {
        int row = queue[head] / n, col = queue[head] % n;
        for (int d = 0; d < 4; d++) {
            int r = row + DIRS[d][0], c = col + DIRS[d][1];
            if (r < 0 || c < 0 || r == m || c == n || grid[r][c] != 0 || time[r][c] >= 0) continue;
            time[r][c] = time[row][col] + 1;
            queue[tail++] = r * n + c;
        }
    }
    free(queue);
}

/* Compares the times at the goal and at its neighbours above and on the left. */
static int waiting_time(int m, int n, int fire[m][n], int person[m][n]) {
    if (person[m - 1][n - 1] < 0) return -1;
    if (fire[m - 1][n - 1] < 0) return 1000000000;
    int spare = fire[m - 1][n - 1] - person[m - 1][n - 1];
    if (spare < 0) return -1;
    bool above = person[m - 2][n - 1] >= 0 && fire[m - 2][n - 1] - person[m - 2][n - 1] > spare;
    bool left = person[m - 1][n - 2] >= 0 && fire[m - 1][n - 2] - person[m - 1][n - 2] > spare;
    return above || left ? spare : spare - 1;
}

int maximum_minutes(int m, int n, int grid[m][n]) {
    int (*fire)[n] = xmalloc((size_t)m * sizeof *fire), (*person)[n] = xmalloc((size_t)m * sizeof *person);
    measure(m, n, grid, true, fire);
    measure(m, n, grid, false, person);
    int result = waiting_time(m, n, fire, person);
    free(fire);
    free(person);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(3, maximum_minutes(GRID(7, {0, 2, 0, 0, 0, 0, 0}, {0, 0, 0, 2, 2, 1, 0}, {0, 2, 0, 0, 1, 2, 0},
                                      {0, 0, 2, 2, 2, 0, 2}, {0, 0, 0, 0, 0, 0, 0})));
    CHECK_INT(-1, maximum_minutes(GRID(4, {0, 0, 0, 0}, {0, 1, 2, 0}, {0, 2, 0, 0})));
    CHECK_INT(1000000000, maximum_minutes(GRID(3, {0, 0, 0}, {2, 2, 0}, {1, 2, 0})));
}
