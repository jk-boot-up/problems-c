//// h
/* A set of intervals of whole numbers. Release it with count_intervals_free. */
typedef struct CountIntervals CountIntervals;

CountIntervals *count_intervals_create(void);
/* Adds the interval from left to right, both included. */
void count_intervals_add(CountIntervals *c, int left, int right);
/* Returns how many numbers lie in at least one interval. */
int count_intervals_count(const CountIntervals *c);
void count_intervals_free(CountIntervals *c);
//// v1
struct CountIntervals {
    int (*intervals)[2]; /* {left, right}, without a common number */
    int size, capacity, count;
};

CountIntervals *count_intervals_create(void) { return xcalloc(1, sizeof(CountIntervals)); }

void count_intervals_add(CountIntervals *c, int left, int right) {
    int kept = 0, new_left = left, new_right = right;
    for (int i = 0; i < c->size; i++) {
        int l = c->intervals[i][0], r = c->intervals[i][1];
        if (r < left || l > right) {
            c->intervals[kept][0] = l;
            c->intervals[kept++][1] = r;
            continue;
        }
        new_left = imin(new_left, l);
        new_right = imax(new_right, r);
        c->count -= r - l + 1;
    }
    if (kept == c->capacity) {
        c->capacity = 2 * c->capacity + 8;
        c->intervals = xrealloc(c->intervals, (size_t)c->capacity * sizeof *c->intervals);
    }
    c->intervals[kept][0] = new_left;
    c->intervals[kept][1] = new_right;
    c->size = kept + 1;
    c->count += new_right - new_left + 1;
}

int count_intervals_count(const CountIntervals *c) { return c->count; }

void count_intervals_free(CountIntervals *c) {
    free(c->intervals);
    free(c);
}
//// v2
struct CountIntervals {
    int (*intervals)[2]; /* {left, right}, sorted, without a common number */
    int size, capacity, count;
};

CountIntervals *count_intervals_create(void) { return xcalloc(1, sizeof(CountIntervals)); }

void count_intervals_add(CountIntervals *c, int left, int right) {
    int lo = 0, hi = c->size; /* search the number of intervals that begin at right or before */
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (c->intervals[mid][0] <= right) lo = mid + 1; else hi = mid;
    }
    int from = lo; /* the intervals from here up to lo are swallowed */
    while (from > 0 && c->intervals[from - 1][1] >= left) {
        const int *other = c->intervals[--from];
        c->count -= other[1] - other[0] + 1;
        left = imin(left, other[0]);
        right = imax(right, other[1]);
    }
    int size = c->size - (lo - from) + 1;
    if (size > c->capacity) {
        c->capacity = 2 * size + 8;
        c->intervals = xrealloc(c->intervals, (size_t)c->capacity * sizeof *c->intervals);
    }
    memmove(c->intervals + from + 1, c->intervals + lo, (size_t)(c->size - lo) * sizeof *c->intervals);
    c->intervals[from][0] = left;
    c->intervals[from][1] = right;
    c->size = size;
    c->count += right - left + 1;
}

int count_intervals_count(const CountIntervals *c) { return c->count; }

void count_intervals_free(CountIntervals *c) {
    free(c->intervals);
    free(c);
}
//// sub
Sorted map of separate intervals => Sorted array of separate intervals
A `TreeMap` stores each interval as `left → right`. `floorEntry(right)` finds the last interval that begins at or before the new end. As long as it overlaps, remove it, subtract its size and extend the new interval. Each interval is removed at most once, so the work is spread over all calls. => The array is sorted by the left ends. A binary search finds the last interval that begins at or before the new end. As long as it overlaps, subtract its size, extend the new interval and go on to the one before. At the end, one `memmove` puts the new interval in the place of all that were swallowed.
* Time: **O(log n)** — amortised for `add`; `count` takes O(1). => * Time: **O(n)** — for `add`: a binary search and one shift; `count` takes O(1).
//// test
TEST(examples) {
    CountIntervals *c = count_intervals_create();
    CHECK_INT(0, count_intervals_count(c));
    count_intervals_add(c, 2, 3);
    count_intervals_add(c, 7, 10);
    CHECK_INT(6, count_intervals_count(c));
    count_intervals_add(c, 5, 8);
    CHECK_INT(8, count_intervals_count(c));
    count_intervals_add(c, 1, 20);
    CHECK_INT(20, count_intervals_count(c));
    count_intervals_add(c, 4, 5);
    CHECK_INT(20, count_intervals_count(c));
    count_intervals_add(c, 1000000000, 1000000000);
    CHECK_INT(21, count_intervals_count(c));
    count_intervals_free(c);
}

TEST(matches_marks) {
    enum { LIMIT = 3000 };
    static bool marked[LIMIT];
    CountIntervals *c = count_intervals_create();
    unsigned seed = 11;
    int count = 0;
    for (int call = 0; call < 400; call++) {
        seed = seed * 1103515245u + 12345u;
        int left = (int)(seed / 65536 % (LIMIT - 30));
        seed = seed * 1103515245u + 12345u;
        int right = left + (int)(seed / 65536 % 30);
        for (int x = left; x <= right; x++) {
            count += !marked[x];
            marked[x] = true;
        }
        count_intervals_add(c, left, right);
        CHECK_INT(count, count_intervals_count(c));
    }
    count_intervals_free(c);
}
