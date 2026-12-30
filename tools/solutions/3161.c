//// h
/*
 * Each of the q queries is {1, x, 0}, which builds an obstacle at x > 0, never twice at the same place, or {2, x, size}. For
 * each of the second kind, writes to out whether a block of this size fits somewhere between 0 and x without an obstacle
 * inside; touching is fine. Returns the number of answers.
 */
int get_results(int (*queries)[3], int q, bool *out);
//// v1
int get_results(int (*queries)[3], int q, bool *out) {
    Vec obstacles = {0}; /* sorted */
    int answers = 0;
    for (int i = 0; i < q; i++) {
        int x = queries[i][1], last = 0;
        if (queries[i][0] == 1) {
            vec_push(&obstacles, x);
            for (int k = obstacles.len - 1; k > 0 && obstacles.data[k - 1] > x; k--) {
                swap_int(&obstacles.data[k], &obstacles.data[k - 1]);
            }
            continue;
        }
        bool fits = false;
        for (int k = 0; k < obstacles.len && obstacles.data[k] <= x; k++) {
            fits |= obstacles.data[k] - last >= queries[i][2];
            last = obstacles.data[k];
        }
        out[answers++] = fits || x - last >= queries[i][2];
    }
    vec_free(&obstacles);
    return answers;
}
//// v2
/* Stores the gap before the obstacle at x in the segment tree, whose leaves begin at size. */
static void set(int *tree, int size, int x, int gap) {
    int i = x + size;
    for (tree[i] = gap; i > 1; i /= 2) tree[i / 2] = imax(tree[i], tree[i ^ 1]);
}

/* Returns the largest gap before an obstacle from 0 to x. */
static int max_up_to(const int *tree, int size, int x) {
    int best = 0;
    for (int l = size, h = x + size + 1; l < h; l /= 2, h /= 2) {
        if (l % 2 == 1) best = imax(best, tree[l++]);
        if (h % 2 == 1) best = imax(best, tree[--h]);
    }
    return best;
}

/* Returns how many of the sorted numbers are at most x. */
static int count_up_to(const Vec *sorted, int x) {
    int lo = 0, hi = sorted->len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (sorted->data[mid] <= x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

int get_results(int (*queries)[3], int q, bool *out) {
    int max = 0, size = 1, answers = 0;
    for (int i = 0; i < q; i++) max = imax(max, queries[i][1]);
    while (size <= max) size *= 2;
    int *tree = xcalloc(2 * (size_t)size, sizeof *tree);
    Vec obstacles = {0}; /* sorted, with 0 */
    vec_push(&obstacles, 0);
    for (int i = 0; i < q; i++) {
        int x = queries[i][1], at = count_up_to(&obstacles, x), last = obstacles.data[at - 1];
        if (queries[i][0] == 2) {
            out[answers++] = imax(x - last, max_up_to(tree, size, last)) >= queries[i][2];
            continue;
        }
        set(tree, size, x, x - last);
        if (at < obstacles.len) set(tree, size, obstacles.data[at], obstacles.data[at] - x);
        vec_push(&obstacles, x);
        memmove(obstacles.data + at + 1, obstacles.data + at, (size_t)(obstacles.len - 1 - at) * sizeof *obstacles.data);
        obstacles.data[at] = x;
    }
    free(tree);
    vec_free(&obstacles);
    return answers;
}
//// sub
A `TreeSet` keeps the obstacles in order. => A sorted array keeps the obstacles in order.
A sorted set holds the obstacles. => A sorted array holds the obstacles.
**O(q log M)** — `M` is the largest coordinate. => **O(q log M)** — `M` is the largest coordinate; in addition, each new obstacle shifts the larger ones in the array, which is a single fast `memmove`.
//// test
TEST(examples) {
    bool out[3];
    CHECK_INT(3, get_results(ROWS(3, {1, 2, 0}, {2, 3, 3}, {2, 3, 1}, {2, 2, 2}), out));
    CHECK(!out[0] && out[1] && out[2]);
    CHECK_INT(3, get_results(ROWS(3, {1, 7, 0}, {2, 7, 6}, {1, 2, 0}, {2, 7, 5}, {2, 7, 6}), out));
    CHECK(out[0] && out[1] && !out[2]);
    CHECK_INT(2, get_results(ROWS(3, {2, 4, 4}, {2, 4, 5}), out));
    CHECK(out[0] && !out[1]);
}

TEST(matches_marks) {
    enum { LIMIT = 200, QUERIES = 300 };
    int queries[QUERIES][3], answers = 0;
    bool out[QUERIES], expected[QUERIES], built[LIMIT] = {false};
    unsigned seed = 7;
    for (int i = 0; i < QUERIES; i++) {
        seed = seed * 1103515245u + 12345u;
        int x = 1 + (int)(seed / 65536 % (LIMIT - 1));
        seed = seed * 1103515245u + 12345u;
        bool build = seed / 65536 % 4 == 0 && !built[x];
        int size = build ? 0 : 1 + (int)(seed / 262144 % 40), run = 0, longest = 0;
        queries[i][0] = build ? 1 : 2;
        queries[i][1] = x;
        queries[i][2] = size;
        if (build) {
            built[x] = true;
            continue;
        }
        for (int p = 1; p <= x; p++) {
            longest = imax(longest, ++run);
            if (built[p]) run = 0;
        }
        expected[answers++] = longest >= size;
    }
    CHECK_INT(answers, get_results(queries, QUERIES, out));
    for (int i = 0; i < answers; i++) CHECK(out[i] == expected[i]);
}
