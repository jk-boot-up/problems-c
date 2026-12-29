//// h
/* Writes to out[i] the number of potions whose product with spells[i] is at least success. */
void successful_pairs(const int *spells, int n, const int *potions, int m, long long success, int *out);
//// v1
void successful_pairs(const int *spells, int n, const int *potions, int m, long long success, int *out) {
    for (int i = 0; i < n; i++) {
        out[i] = 0;
        for (int j = 0; j < m; j++) out[i] += (long long)spells[i] * potions[j] >= success;
    }
}
//// v2
void successful_pairs(const int *spells, int n, const int *potions, int m, long long success, int *out) {
    int *p = copy_ints(potions, m);
    sort_ints(p, m);
    for (int i = 0; i < n; i++) {
        long long need = (success + spells[i] - 1) / spells[i]; /* rounded up */
        int lo = 0, hi = m;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (p[mid] < need) lo = mid + 1; else hi = mid;
        }
        out[i] = m - lo;
    }
    free(p);
}
//// test
TEST(examples) {
    int out[3];
    successful_pairs(INTS(5, 1, 3), INTS(1, 2, 3, 4, 5), 7, out);
    CHECK_ARR(out, 3, 4, 0, 3);
    successful_pairs(INTS(3, 1, 2), INTS(8, 5, 8), 16, out);
    CHECK_ARR(out, 3, 2, 0, 2);
}
