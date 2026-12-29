//// h
/*
 * A frog starts in lane 2 of 3. obstacles[i] is the blocked lane at point i, or 0. Returns the fewest changes of the lane to
 * get to the last point.
 */
int min_side_jumps(const int *obstacles, int n);
//// v1
int min_side_jumps(const int *obstacles, int n) {
    int lane = 2, jumps = 0;
    for (int i = 0; i + 1 < n; i++) {
        if (obstacles[i + 1] != lane) continue;
        jumps++;
        if (obstacles[i] != 0) { /* only one other lane is free at this point */
            lane = 6 - lane - obstacles[i];
            continue;
        }
        int k = i + 1; /* the next obstacle in one of the other two lanes decides */
        while (k < n && (obstacles[k] == lane || obstacles[k] == 0)) k++;
        lane = k == n ? lane % 3 + 1 : 6 - lane - obstacles[k];
    }
    return jumps;
}
//// v2
int min_side_jumps(const int *obstacles, int n) {
    int cost[] = {1, 0, 1}; /* jumps to be in each lane at the current point */
    for (int i = 0; i < n; i++) {
        int blocked = obstacles[i] - 1;
        if (blocked >= 0) cost[blocked] = 1000000;
        int jump = imin(cost[0], imin(cost[1], cost[2])) + 1;
        for (int lane = 0; lane < 3; lane++) {
            if (lane != blocked) cost[lane] = imin(cost[lane], jump);
        }
    }
    return imin(cost[0], imin(cost[1], cost[2]));
}
//// test
TEST(examples) {
    CHECK_INT(2, min_side_jumps(INTS(0, 1, 2, 3, 0)));
    CHECK_INT(0, min_side_jumps(INTS(0, 1, 1, 3, 3, 0)));
    CHECK_INT(2, min_side_jumps(INTS(0, 2, 1, 0, 3, 0)));
    CHECK_INT(0, min_side_jumps(INTS(0, 0)));
}
