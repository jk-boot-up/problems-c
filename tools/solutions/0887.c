//// h
/*
 * An egg breaks if it falls from above an unknown floor (0 to n). Returns the fewest moves that always suffice to find this
 * floor with k eggs.
 */
int super_egg_drop(int k, int n);
//// v1
int super_egg_drop(int k, int n) {
    int *moves = xmalloc(((size_t)n + 1) * sizeof *moves), *fewer = xmalloc(((size_t)n + 1) * sizeof *fewer);
    for (int f = 0; f <= n; f++) moves[f] = f; /* one egg: floor by floor */
    for (int e = 2; e <= k; e++) {
        int *old = fewer; /* fewer: the moves with one egg less */
        fewer = moves;
        moves = old;
        moves[0] = 0;
        for (int f = 1; f <= n; f++) {
            int lo = 1, hi = f; /* first floor at which breaking is at least as bad */
            while (lo < hi) {
                int x = lo + (hi - lo) / 2;
                if (fewer[x - 1] >= moves[f - x]) hi = x; else lo = x + 1;
            }
            int best = imax(fewer[lo - 1], moves[f - lo]);
            if (lo > 1) best = imin(best, imax(fewer[lo - 2], moves[f - lo + 1]));
            moves[f] = 1 + best;
        }
    }
    int result = moves[n];
    free(moves);
    free(fewer);
    return result;
}
//// v2
int super_egg_drop(int k, int n) {
    int *floors = xcalloc((size_t)k + 1, sizeof *floors), moves = 0; /* floors that can be covered with e eggs */
    for (; floors[k] < n; moves++) {
        for (int e = k; e > 0; e--) floors[e] += floors[e - 1] + 1;
    }
    free(floors);
    return moves;
}
//// test
TEST(examples) {
    CHECK_INT(2, super_egg_drop(1, 2));
    CHECK_INT(3, super_egg_drop(2, 6));
    CHECK_INT(4, super_egg_drop(3, 14));
    CHECK_INT(14, super_egg_drop(2, 100));
    CHECK_INT(14, super_egg_drop(100, 10000));
}
