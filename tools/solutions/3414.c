//// h
/*
 * Chooses at most 4 of the n intervals {left, right, weight}, without a common point, with the largest total weight. Returns
 * their sorted indices; of several choices the lexicographically smallest one. The caller frees the result.
 */
Vec maximum_weight(int (*intervals)[3], int n);
//// v1
typedef struct {
    long long weight;
    int picks[4], size;
} Choice;

/* Tries to add further intervals from this index on. */
static void choose(int (*intervals)[3], int n, int from, Choice *now, Choice *best) {
    if (now->weight > best->weight) *best = *now;
    if (now->size == 4) return;
    for (int i = from; i < n; i++) {
        bool possible = true;
        for (int k = 0; k < now->size; k++) {
            const int *p = intervals[now->picks[k]];
            possible &= p[1] < intervals[i][0] || intervals[i][1] < p[0];
        }
        if (!possible) continue;
        now->picks[now->size++] = i;
        now->weight += intervals[i][2];
        choose(intervals, n, i + 1, now, best);
        now->weight -= intervals[i][2];
        now->size--;
    }
}

Vec maximum_weight(int (*intervals)[3], int n) {
    Choice now = {0}, best = {0};
    choose(intervals, n, 0, &now, &best);
    return vec_copy(best.picks, best.size);
}
//// v2
typedef struct {
    long long weight;
    int picks[4], size; /* sorted */
} Choice;

static Choice added(Choice c, int index, int weight) {
    int at = c.size++;
    for (; at > 0 && c.picks[at - 1] > index; at--) c.picks[at] = c.picks[at - 1];
    c.picks[at] = index;
    c.weight += weight;
    return c;
}

static bool beats(const Choice *a, const Choice *b) {
    if (a->weight != b->weight) return a->weight > b->weight;
    for (int i = 0; i < a->size && i < b->size; i++) {
        if (a->picks[i] != b->picks[i]) return a->picks[i] < b->picks[i];
    }
    return a->size < b->size;
}

Vec maximum_weight(int (*intervals)[3], int n) {
    int (*order)[2] = xmalloc((size_t)n * sizeof *order); /* {right end, index} */
    for (int i = 0; i < n; i++) {
        order[i][0] = intervals[i][1];
        order[i][1] = i;
    }
    qsort(order, (size_t)n, sizeof *order, cmp_first);
    Choice (*best)[5] = xcalloc((size_t)n + 1, sizeof *best); /* best[i][c]: up to c of the first i intervals */
    for (int i = 0; i < n; i++) {
        const int *interval = intervals[order[i][1]];
        int lo = 0, hi = i; /* number of intervals that end before this one starts */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (order[mid][0] < interval[0]) lo = mid + 1; else hi = mid;
        }
        for (int c = 1; c <= 4; c++) {
            Choice take = added(best[lo][c - 1], order[i][1], interval[2]);
            best[i + 1][c] = beats(&take, &best[i][c]) ? take : best[i][c];
        }
    }
    Vec result = vec_copy(best[n][4].picks, best[n][4].size);
    free(order);
    free(best);
    return result;
}
//// sub
`best[c][i]` is the best choice => `best[i][c]` is the best choice
//// test
TEST(examples) {
    CHECK_VEC("[2,3]", maximum_weight(ROWS(3, {1, 3, 2}, {4, 5, 2}, {1, 5, 5}, {6, 9, 3}, {6, 7, 1}, {8, 9, 1})));
    CHECK_VEC("[1,3,5,6]", maximum_weight(ROWS(3, {5, 8, 1}, {6, 7, 7}, {4, 7, 3}, {9, 10, 6}, {7, 8, 2}, {11, 14, 3},
                                               {3, 5, 5})));
    CHECK_VEC("[0]", maximum_weight(ROWS(3, {1, 5, 4}, {5, 9, 4})));
}
