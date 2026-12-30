//// h
/*
 * The rows are strings of '.' (free) and '+' (wall). Returns the fewest steps from the entrance {row, column} to another
 * free cell on the border, or -1.
 */
int nearest_exit(int m, int n, char maze[m][n + 1], const int entrance[2]);
//// v1
static const int DIRS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

int nearest_exit(int m, int n, char maze[m][n + 1], const int entrance[2]) {
    int goal = entrance[0] * n + entrance[1], head = 0, tail = 0;
    int *distance = xmalloc((size_t)(m * n) * sizeof *distance), *queue = xmalloc((size_t)(m * n) * sizeof *queue);
    for (int i = 0; i < m * n; i++) {
        int r = i / n, c = i % n;
        bool border = r == 0 || c == 0 || r == m - 1 || c == n - 1;
        distance[i] = -1;
        if (!border || maze[r][c] == '+' || i == goal) continue;
        distance[i] = 0;
        queue[tail++] = i;
    }
    while (head < tail) {
        int cell = queue[head++];
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || c < 0 || r == m || c == n || maze[r][c] == '+' || distance[r * n + c] >= 0) continue;
            distance[r * n + c] = distance[cell] + 1;
            queue[tail++] = r * n + c;
        }
    }
    int result = distance[goal];
    free(distance);
    free(queue);
    return result;
}
//// v2
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int nearest_exit(int m, int n, char maze[m][n + 1], const int entrance[2]) {
    int start = entrance[0] * n + entrance[1], head = 0, tail = 0, result = -1;
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue);
    seen[start] = true;
    queue[tail++] = start;
    for (int steps = 0; head < tail && result < 0; steps++) {
        for (int level_end = tail; head < level_end && result < 0; head++) {
            int row = queue[head] / n, column = queue[head] % n;
            bool border = row == 0 || column == 0 || row == m - 1 || column == n - 1;
            if (border && steps > 0) result = steps;
            for (int d = 0; d < 4; d++) {
                int r = row + DIRS[d][0], c = column + DIRS[d][1];
                if (r < 0 || r >= m || c < 0 || c >= n || maze[r][c] != '.' || seen[r * n + c]) continue;
                seen[r * n + c] = true;
                queue[tail++] = r * n + c;
            }
        }
    }
    free(seen);
    free(queue);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(1, nearest_exit(CGRID(4, "++.+", "...+", "+++."), (int[]){1, 2}));
    CHECK_INT(2, nearest_exit(CGRID(3, "+++", "...", "+++"), (int[]){1, 0}));
    CHECK_INT(-1, nearest_exit(CGRID(2, ".+"), (int[]){0, 0}));
}
