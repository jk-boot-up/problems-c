//// h
/*
 * Each of the n flowers is in bloom on the days {first, last}. Writes to answer[i] how many are in bloom when person i of
 * count arrives, on day people[i].
 */
void full_bloom_flowers(int (*flowers)[2], int n, const int *people, int count, int *answer);
//// v1
void full_bloom_flowers(int (*flowers)[2], int n, const int *people, int count, int *answer) {
    for (int j = 0; j < count; j++) {
        answer[j] = 0;
        for (int i = 0; i < n; i++) answer[j] += flowers[i][0] <= people[j] && people[j] <= flowers[i][1];
    }
}
//// v2
void full_bloom_flowers(int (*flowers)[2], int n, const int *people, int count, int *answer) {
    int (*change)[2] = xmalloc(2 * (size_t)n * sizeof *change), open = 0; /* {day, difference} */
    for (int i = 0; i < n; i++) {
        change[2 * i][0] = flowers[i][0];
        change[2 * i][1] = 1;
        change[2 * i + 1][0] = flowers[i][1] + 1;
        change[2 * i + 1][1] = -1;
    }
    qsort(change, 2 * (size_t)n, sizeof *change, cmp_first);
    for (int i = 0; i < 2 * n; i++) change[i][1] = open += change[i][1]; /* now {day, open flowers} */
    for (int j = 0; j < count; j++) {
        int lo = 0, hi = 2 * n; /* search the first change after the day */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (change[mid][0] <= people[j]) lo = mid + 1; else hi = mid;
        }
        answer[j] = lo > 0 ? change[lo - 1][1] : 0;
    }
    free(change);
}
//// v3
/* Returns how many of the sorted values are smaller than x. */
static int below(const int *sorted, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (sorted[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

void full_bloom_flowers(int (*flowers)[2], int n, const int *people, int count, int *answer) {
    int *starts = xmalloc((size_t)n * sizeof *starts), *ends = xmalloc((size_t)n * sizeof *ends);
    for (int i = 0; i < n; i++) {
        starts[i] = flowers[i][0];
        ends[i] = flowers[i][1];
    }
    sort_ints(starts, n);
    sort_ints(ends, n);
    for (int j = 0; j < count; j++) answer[j] = below(starts, n, people[j] + 1) - below(ends, n, people[j]);
    free(starts);
    free(ends);
}
//// sub
Difference map => Sorted changes
A `TreeMap` stores the changes. => A sorted array stores the changes.
`floorEntry` finds => A binary search finds
map operations => sorting and binary searches
//// test
TEST(examples) {
    int answer[4];
    full_bloom_flowers(ROWS(2, {1, 6}, {3, 7}, {9, 12}, {4, 13}), INTS(2, 3, 7, 11), answer);
    CHECK_ARR(answer, 4, 1, 2, 2, 2);
    full_bloom_flowers(ROWS(2, {1, 10}, {3, 3}), INTS(3, 3, 2), answer);
    CHECK_ARR(answer, 3, 2, 2, 1);
    full_bloom_flowers(ROWS(2, {5, 6}), INTS(4, 5, 6, 7), answer);
    CHECK_ARR(answer, 4, 0, 1, 1, 0);
}
