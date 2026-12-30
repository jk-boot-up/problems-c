//// h
/*
 * The grid has m rows: '@' is the start, '#' a wall, small letters are keys and capital letters their locks. Returns the
 * fewest steps to collect all keys (1 to 6), or -1.
 */
int shortest_path_all_keys(char *const *grid, int m);
//// v1
static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

typedef struct {
    char *const *grid;
    int m, n, all, best; /* all: one bit per key */
} State;

static bool can_enter(char cell, int keys) {
    return cell != '#' && (!isupper((unsigned char)cell) || (keys >> (cell - 'A') & 1));
}

static void collect(State *s, int from, int keys, int steps) {
    if (keys == s->all) s->best = imin(s->best, steps);
    if (keys == s->all || steps >= s->best) return;
    int cells = s->m * s->n, n = s->n;
    int *distance = xmalloc((size_t)cells * sizeof *distance), *queue = xmalloc((size_t)cells * sizeof *queue);
    int head = 0, tail = 0;
    for (int i = 0; i < cells; i++) distance[i] = -1;
    distance[from] = 0;
    queue[tail++] = from;
    while (head < tail) {
        int at = queue[head++];
        char here = s->grid[at / n][at % n];
        if (islower((unsigned char)here) && !(keys >> (here - 'a') & 1)) {
            collect(s, at, keys | 1 << (here - 'a'), steps + distance[at]);
            continue; /* passing a new key means collecting it */
        }
        for (int d = 0; d < 4; d++) {
            int r = at / n + DIRS[d][0], c = at % n + DIRS[d][1];
            if (r < 0 || c < 0 || r == s->m || c == n || distance[r * n + c] >= 0 || !can_enter(s->grid[r][c], keys)) continue;
            distance[r * n + c] = distance[at] + 1;
            queue[tail++] = r * n + c;
        }
    }
    free(distance);
    free(queue);
}

int shortest_path_all_keys(char *const *grid, int m) {
    State s = {.grid = grid, .m = m, .n = (int)strlen(grid[0]), .best = INT_MAX};
    int start = 0;
    for (int i = 0; i < m * s.n; i++) {
        char x = grid[i / s.n][i % s.n];
        if (x == '@') start = i;
        if (islower((unsigned char)x)) s.all |= 1 << (x - 'a');
    }
    collect(&s, start, 0, 0);
    return s.best == INT_MAX ? -1 : s.best;
}
//// v2
int shortest_path_all_keys(char *const *grid, int m) {
    static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    int n = (int)strlen(grid[0]), all = 0, start = 0;
    for (int i = 0; i < m * n; i++) {
        char x = grid[i / n][i % n];
        if (x == '@') start = i;
        if (islower((unsigned char)x)) all |= 1 << (x - 'a');
    }
    int sets = all + 1, states = m * n * sets; /* state: cell * sets + collected keys */
    int *steps = xmalloc((size_t)states * sizeof *steps), *queue = xmalloc((size_t)states * sizeof *queue);
    int head = 0, tail = 0, result = -1;
    for (int i = 0; i < states; i++) steps[i] = -1; /* not seen */
    steps[start * sets] = 0;
    queue[tail++] = start * sets;
    while (head < tail && result < 0) {
        int state = queue[head++], cell = state / sets;
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1], keys = state % sets;
            if (r < 0 || c < 0 || r == m || c == n || grid[r][c] == '#') continue;
            char x = grid[r][c];
            if (isupper((unsigned char)x) && !(keys >> (x - 'A') & 1)) continue;
            if (islower((unsigned char)x)) keys |= 1 << (x - 'a');
            int next = (r * n + c) * sets + keys;
            if (steps[next] >= 0) continue;
            steps[next] = steps[state] + 1;
            if (keys == all && result < 0) result = steps[next];
            queue[tail++] = next;
        }
    }
    free(steps);
    free(queue);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(8, shortest_path_all_keys(STRS("@.a..", "###.#", "b.A.B")));
    CHECK_INT(6, shortest_path_all_keys(STRS("@..aA", "..B#.", "....b")));
    CHECK_INT(-1, shortest_path_all_keys(STRS("@Aa")));
    CHECK_INT(1, shortest_path_all_keys(STRS("@a")));
}
