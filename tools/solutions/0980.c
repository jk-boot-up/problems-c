//// h
/*
 * Returns the number of ways from the cell 1 to the cell 2 that visit every free cell (0) exactly once; -1 is an obstacle.
 * There are at most 20 cells.
 */
int unique_paths_iii(int m, int n, int grid[m][n]);
//// v1
static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

typedef struct {
    int m, n, all, end; /* all: one bit for each cell without an obstacle */
    HashMap memo;
} State;

static int ways(State *s, int cell, int seen) {
    if (cell == s->end) return seen == s->all;
    int key = seen << 5 | cell, sum = 0;
    const long long *known = map_find(&s->memo, key);
    if (known) return (int)*known;
    for (int d = 0; d < 4; d++) {
        int r = cell / s->n + DIRS[d][0], c = cell % s->n + DIRS[d][1];
        if (r < 0 || c < 0 || r == s->m || c == s->n) continue;
        int next = 1 << (r * s->n + c);
        if ((s->all & next) && !(seen & next)) sum += ways(s, r * s->n + c, seen | next);
    }
    map_put(&s->memo, key, sum);
    return sum;
}

int unique_paths_iii(int m, int n, int grid[m][n]) {
    State s = {.m = m, .n = n};
    int start = 0;
    for (int i = 0; i < m * n; i++) {
        int x = grid[i / n][i % n];
        if (x >= 0) s.all |= 1 << i;
        if (x == 1) start = i;
        if (x == 2) s.end = i;
    }
    int result = ways(&s, start, 1 << start);
    map_free(&s.memo);
    return result;
}
//// v2
/* left: number of cells that still have to be visited after this one */
static int walk(int m, int n, int grid[m][n], int r, int c, int left) {
    if (r < 0 || c < 0 || r == m || c == n || grid[r][c] < 0) return 0;
    if (grid[r][c] == 2) return left == 0;
    int before = grid[r][c];
    grid[r][c] = -1;
    int paths = walk(m, n, grid, r + 1, c, left - 1) + walk(m, n, grid, r - 1, c, left - 1)
              + walk(m, n, grid, r, c + 1, left - 1) + walk(m, n, grid, r, c - 1, left - 1);
    grid[r][c] = before;
    return paths;
}

int unique_paths_iii(int m, int n, int grid[m][n]) {
    int left = 0, start = 0;
    for (int i = 0; i < m * n; i++) {
        left += grid[i / n][i % n] >= 0;
        if (grid[i / n][i % n] == 1) start = i;
    }
    return walk(m, n, grid, start / n, start % n, left - 1);
}
//// test
TEST(examples) {
    CHECK_INT(2, unique_paths_iii(GRID(4, {1, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 2, -1})));
    CHECK_INT(4, unique_paths_iii(GRID(4, {1, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 2})));
    CHECK_INT(0, unique_paths_iii(GRID(2, {0, 1}, {2, 0})));
}
