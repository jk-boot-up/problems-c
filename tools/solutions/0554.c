//// h
/*
 * Each of the n rows of a wall lists the widths of its bricks; all rows are equally wide. A vertical line, not at the border,
 * crosses all bricks except where it runs along an edge. Returns the fewest bricks it can cross.
 */
int least_bricks(const Vec *wall, int n);
//// v1
static int crossed(const Vec *wall, int n, int position) {
    int count = 0;
    for (int r = 0; r < n; r++) {
        int at = 0;
        for (int i = 0; at < position; i++) at += wall[r].data[i];
        count += at != position;
    }
    return count;
}

int least_bricks(const Vec *wall, int n) {
    int best = n;
    for (int r = 0; r < n; r++) {
        int at = 0;
        for (int i = 0; i < wall[r].len - 1; i++) {
            at += wall[r].data[i];
            best = imin(best, crossed(wall, n, at));
        }
    }
    return best;
}
//// v2
int least_bricks(const Vec *wall, int n) {
    HashMap edges = {0}; /* rows with an edge at each position */
    int most = 0;
    for (int r = 0; r < n; r++) {
        int at = 0;
        for (int i = 0; i < wall[r].len - 1; i++) {
            at += wall[r].data[i];
            most = imax(most, (int)++*map_at(&edges, at));
        }
    }
    map_free(&edges);
    return n - most;
}
//// test
#define ROW(...) {.data = (int[]){__VA_ARGS__}, .len = COUNT(int, __VA_ARGS__)}

TEST(examples) {
    Vec one[] = {ROW(1, 2, 2, 1), ROW(3, 1, 2), ROW(1, 3, 2), ROW(2, 4), ROW(3, 1, 2), ROW(1, 3, 1, 1)};
    CHECK_INT(2, least_bricks(one, 6));
    Vec two[] = {ROW(1), ROW(1), ROW(1)};
    CHECK_INT(3, least_bricks(two, 3));
    Vec three[] = {ROW(1, 1), ROW(1, 1)};
    CHECK_INT(0, least_bricks(three, 2));
}
