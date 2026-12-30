//// h
/* A set of numbers that is changed by whole ranges from left up to, but without, right. Release it with range_module_free. */
typedef struct RangeModule RangeModule;

RangeModule *range_module_create(void);
void range_module_add(RangeModule *m, int left, int right);
/* Returns whether all numbers of the range are in the set. */
bool range_module_query(const RangeModule *m, int left, int right);
void range_module_remove(RangeModule *m, int left, int right);
void range_module_free(RangeModule *m);
//// v1
typedef struct {
    int left, right;
} Range;

struct RangeModule {
    Range *ranges;
    int size;
};

RangeModule *range_module_create(void) { return xcalloc(1, sizeof(RangeModule)); }

/* Takes over the new array of ranges. */
static void set_ranges(RangeModule *m, Range *ranges, int size) {
    free(m->ranges);
    m->ranges = ranges;
    m->size = size;
}

void range_module_add(RangeModule *m, int left, int right) {
    Range *next = xmalloc(((size_t)m->size + 1) * sizeof *next);
    int size = 0;
    for (int i = 0; i < m->size; i++) {
        Range r = m->ranges[i];
        if (r.right < left || r.left > right) {
            next[size++] = r;
        } else {
            left = imin(left, r.left);
            right = imax(right, r.right);
        }
    }
    next[size++] = (Range){left, right};
    set_ranges(m, next, size);
}

bool range_module_query(const RangeModule *m, int left, int right) {
    for (int i = 0; i < m->size; i++) {
        if (m->ranges[i].left <= left && right <= m->ranges[i].right) return true;
    }
    return false;
}

void range_module_remove(RangeModule *m, int left, int right) {
    Range *next = xmalloc((2 * (size_t)m->size + 1) * sizeof *next);
    int size = 0;
    for (int i = 0; i < m->size; i++) {
        Range r = m->ranges[i];
        if (r.left < imin(r.right, left)) next[size++] = (Range){r.left, imin(r.right, left)};
        if (imax(r.left, right) < r.right) next[size++] = (Range){imax(r.left, right), r.right};
    }
    set_ranges(m, next, size);
}

void range_module_free(RangeModule *m) {
    free(m->ranges);
    free(m);
}
//// v2
typedef struct {
    int left, right;
} Range;

struct RangeModule {
    Range *ranges; /* in ascending order; they do not even touch */
    int size, capacity;
};

RangeModule *range_module_create(void) { return xcalloc(1, sizeof(RangeModule)); }

/* Returns the index of the first range that ends at x or later. */
static int first_ending(const RangeModule *m, int x) {
    int lo = 0, hi = m->size;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (m->ranges[mid].right < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

/* Returns the index of the first range that starts behind x. */
static int first_starting_behind(const RangeModule *m, int x) {
    int lo = 0, hi = m->size;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (m->ranges[mid].left <= x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

/* Puts count other ranges in the place of those with the indices from up to, but without, to. */
static void replace(RangeModule *m, int from, int to, const Range *others, int count) {
    int size = m->size - (to - from) + count;
    if (size > m->capacity) {
        m->capacity = 2 * size;
        m->ranges = xrealloc(m->ranges, (size_t)m->capacity * sizeof(Range));
    }
    if (size == 0) {
        m->size = 0;
        return;
    }
    memmove(m->ranges + from + count, m->ranges + to, (size_t)(m->size - to) * sizeof(Range));
    memcpy(m->ranges + from, others, (size_t)count * sizeof(Range));
    m->size = size;
}

void range_module_add(RangeModule *m, int left, int right) {
    int from = first_ending(m, left), to = first_starting_behind(m, right);
    if (from < to) { /* these overlap or touch */
        left = imin(left, m->ranges[from].left);
        right = imax(right, m->ranges[to - 1].right);
    }
    replace(m, from, to, &(Range){left, right}, 1);
}

bool range_module_query(const RangeModule *m, int left, int right) {
    int i = first_starting_behind(m, left) - 1;
    return i >= 0 && m->ranges[i].right >= right;
}

void range_module_remove(RangeModule *m, int left, int right) {
    int from = first_ending(m, left + 1), to = first_starting_behind(m, right - 1), count = 0;
    if (from >= to) return;
    Range first = m->ranges[from], last = m->ranges[to - 1], rest[2]; /* what sticks out on both sides */
    if (first.left < left) rest[count++] = (Range){first.left, left};
    if (last.right > right) rest[count++] = (Range){right, last.right};
    replace(m, from, to, rest, count);
}

void range_module_free(RangeModule *m) {
    free(m->ranges);
    free(m);
}
//// sub
Disjoint ranges in a sorted map => Disjoint ranges in a sorted array
**TreeMap from start to end.** => **Array in ascending order.** Binary searches find the ranges.
**O(k log n)** — per call, `k` ranges are replaced; each added range is deleted only once, so O(log n) on average. => **O(log n)** — for a query. Adding and removing also shift the ranges behind the change, up to n, which `memmove` does very fast.
//// test
TEST(example) {
    RangeModule *m = range_module_create();
    range_module_add(m, 10, 20);
    range_module_remove(m, 14, 16);
    CHECK(range_module_query(m, 10, 14));
    CHECK(!range_module_query(m, 13, 15));
    CHECK(range_module_query(m, 16, 17));
    range_module_add(m, 14, 16);
    CHECK(range_module_query(m, 10, 20));
    range_module_add(m, 30, 40);
    range_module_add(m, 15, 35);
    CHECK(range_module_query(m, 10, 40));
    range_module_remove(m, 5, 12);
    CHECK(!range_module_query(m, 11, 13));
    CHECK(range_module_query(m, 12, 40));
    range_module_remove(m, 1, 100);
    CHECK(!range_module_query(m, 20, 21));
    range_module_free(m);
}

TEST(matches_marked_numbers) {
    RangeModule *m = range_module_create();
    bool marked[100] = {false};
    unsigned seed = 8;
    for (int i = 0; i < 4000; i++) {
        seed = seed * 1103515245u + 12345u;
        int left = (int)(seed / 65536 % 90), right = left + 1 + (int)(seed / 8388608 % 10);
        seed = seed * 1103515245u + 12345u;
        int what = (int)(seed / 65536 % 3);
        if (what == 0) range_module_add(m, left, right);
        if (what == 1) range_module_remove(m, left, right);
        bool all = true;
        for (int x = left; x < right; x++) {
            if (what < 2) marked[x] = what == 0;
            all &= marked[x];
        }
        CHECK_INT(all, range_module_query(m, left, right));
    }
    range_module_free(m);
}
