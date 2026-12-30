//// h
/*
 * A robot starts at (0, 0) and looks to the north. The command -2 turns it left, -1 right, and 1 to 9 are steps forward; it
 * stops in front of an obstacle. Returns the largest squared distance from the start it has after a command.
 */
int robot_sim(const int *commands, int n, int (*obstacles)[2], int count);
//// v1
typedef struct {
    int line, place;
} Obstacle;

static int by_line(const void *a, const void *b) {
    const Obstacle *p = a, *q = b;
    return p->line != q->line ? cmp_int(&p->line, &q->line) : cmp_int(&p->place, &q->place);
}

/* Returns where a walk along the line ends that goes by steps (negative: backwards) from the place from. */
static int walk(const Obstacle *sorted, int count, int line, int from, int by) {
    int lo = 0, hi = count; /* search the first obstacle that lies behind the place, or at it if we walk backwards */
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        const Obstacle *o = &sorted[mid];
        bool before = o->line != line ? o->line < line : by > 0 ? o->place <= from : o->place < from;
        if (before) lo = mid + 1; else hi = mid;
    }
    if (by > 0 && lo < count && sorted[lo].line == line) return imin(from + by, sorted[lo].place - 1);
    if (by < 0 && lo > 0 && sorted[lo - 1].line == line) return imax(from + by, sorted[lo - 1].place + 1);
    return from + by;
}

int robot_sim(const int *commands, int n, int (*obstacles)[2], int count) {
    size_t size = ((size_t)count + 1) * sizeof(Obstacle);
    Obstacle *columns = xmalloc(size), *rows = xmalloc(size);
    for (int i = 0; i < count; i++) {
        columns[i] = (Obstacle){obstacles[i][0], obstacles[i][1]};
        rows[i] = (Obstacle){obstacles[i][1], obstacles[i][0]};
    }
    qsort(columns, (size_t)count, sizeof *columns, by_line);
    qsort(rows, (size_t)count, sizeof *rows, by_line);
    int x = 0, y = 0, d = 0, best = 0; /* d: 0 north, 1 east, 2 south, 3 west */
    for (int i = 0; i < n; i++) {
        int c = commands[i];
        if (c < 0) {
            d = (d + (c == -1 ? 1 : 3)) % 4;
            continue;
        }
        if (d % 2 == 0) y = walk(columns, count, x, y, d == 0 ? c : -c);
        else x = walk(rows, count, y, x, d == 1 ? c : -c);
        best = imax(best, x * x + y * y);
    }
    free(columns);
    free(rows);
    return best;
}
//// v2
static long long key(int x, int y) { return x * 1000003LL + y; }

int robot_sim(const int *commands, int n, int (*obstacles)[2], int count) {
    static const int DX[] = {0, 1, 0, -1}, DY[] = {1, 0, -1, 0};
    HashMap blocked = {0};
    for (int i = 0; i < count; i++) map_add(&blocked, key(obstacles[i][0], obstacles[i][1]));
    int x = 0, y = 0, d = 0, best = 0;
    for (int i = 0; i < n; i++) {
        if (commands[i] == -1) d = (d + 1) % 4;
        if (commands[i] == -2) d = (d + 3) % 4;
        for (int steps = commands[i]; steps > 0 && !map_has(&blocked, key(x + DX[d], y + DY[d])); steps--) {
            x += DX[d];
            y += DY[d];
        }
        best = imax(best, x * x + y * y);
    }
    map_free(&blocked);
    return best;
}
//// sub
in the direction of travel with a sorted set, => in the direction of travel with a binary search in a sorted array,
//// test
TEST(examples) {
    CHECK_INT(25, robot_sim(INTS(4, -1, 3), NULL, 0));
    CHECK_INT(65, robot_sim(INTS(4, -1, 4, -2, 4), ROWS(2, {2, 4})));
    CHECK_INT(36, robot_sim(INTS(6, -1, -1, 6), ROWS(2, {0, 0})));
}

TEST(obstacles_on_all_sides) {
    int obstacles[][2] = {{0, 3}, {3, 0}, {0, -4}, {-5, 0}, {1, 1}, {-1, 1}};
    CHECK_INT(4, robot_sim(INTS(9), obstacles, 6));
    CHECK_INT(4, robot_sim(INTS(-1, 9), obstacles, 6));
    CHECK_INT(9, robot_sim(INTS(-1, -1, 9), obstacles, 6));
    CHECK_INT(16, robot_sim(INTS(-2, 9), obstacles, 6));
}
