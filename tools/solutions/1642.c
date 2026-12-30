//// h
/*
 * Going to a higher building costs one ladder, or as many bricks as the difference. Returns the index of the last of the n
 * buildings that can be reached.
 */
int furthest_building(const int *heights, int n, int bricks, int ladders);
//// v1
static bool reachable(const int *h, int target, int bricks, int ladders) {
    int *climbs = xmalloc(((size_t)target + 1) * sizeof *climbs);
    long long need = 0;
    for (int i = 0; i < target; i++) climbs[i] = imax(0, h[i + 1] - h[i]);
    sort_ints(climbs, target);
    for (int i = 0; i < target - ladders; i++) need += climbs[i];
    free(climbs);
    return need <= bricks;
}

int furthest_building(const int *heights, int n, int bricks, int ladders) {
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo + 1) / 2;
        if (reachable(heights, mid, bricks, ladders)) lo = mid; else hi = mid - 1;
    }
    return lo;
}
//// v2
int furthest_building(const int *heights, int n, int bricks, int ladders) {
    Heap on_ladders = {0};
    int at = 0;
    for (; at + 1 < n; at++) {
        int climb = heights[at + 1] - heights[at];
        if (climb <= 0) continue;
        heap_push(&on_ladders, climb, 0, 0);
        if (on_ladders.len > ladders) bricks -= (int)heap_pop(&on_ladders).key;
        if (bricks < 0) break;
    }
    heap_free(&on_ladders);
    return at;
}
//// test
TEST(examples) {
    CHECK_INT(4, furthest_building(INTS(4, 2, 7, 6, 9, 14, 12), 5, 1));
    CHECK_INT(7, furthest_building(INTS(4, 12, 2, 7, 3, 18, 20, 3, 19), 10, 2));
    CHECK_INT(3, furthest_building(INTS(14, 3, 19, 3), 17, 0));
    CHECK_INT(0, furthest_building(INTS(5), 0, 0));
}
