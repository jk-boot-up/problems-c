//// h
/*
 * At most num_ops characters of the string of zeros and ones may be flipped. Returns the smallest possible length of the
 * longest run of equal characters.
 */
int min_length(const char *s, int num_ops);
//// v1
int min_length(const char *s, int num_ops) {
    int n = (int)strlen(s), odd = 0;
    for (int i = 0; i < n; i++) odd += s[i] - '0' != i % 2;
    if (imin(odd, n - odd) <= num_ops) return 1;
    Heap groups = {0}; /* -longest piece, length of the group, number of pieces */
    for (int i = 1, from = 0; i <= n; i++) {
        if (s[i] == s[from]) continue;
        heap_push(&groups, from - i, i - from, 1);
        from = i;
    }
    while (num_ops-- > 0) {
        HeapItem g = heap_pop(&groups);
        heap_push(&groups, -(g.key2 / (g.value + 1)), g.key2, g.value + 1);
    }
    int longest = (int)-heap_top(&groups).key;
    heap_free(&groups);
    return imax(2, longest);
}
//// v2
/* Returns how many flips are needed so that no run is longer than length >= 2. */
static int flips(const char *s, int n, int length) {
    int flips = 0;
    for (int i = 1, from = 0; i <= n; i++) {
        if (s[i] == s[from]) continue;
        flips += (i - from) / (length + 1);
        from = i;
    }
    return flips;
}

int min_length(const char *s, int num_ops) {
    int n = (int)strlen(s), odd = 0;
    for (int i = 0; i < n; i++) odd += s[i] - '0' != i % 2;
    if (imin(odd, n - odd) <= num_ops) return 1;
    int lo = 2, hi = n;
    while (lo < hi) {
        int length = lo + (hi - lo) / 2;
        if (flips(s, n, length) <= num_ops) hi = length; else lo = length + 1;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(2, min_length("000001", 1));
    CHECK_INT(1, min_length("0000", 2));
    CHECK_INT(1, min_length("0101", 0));
    CHECK_INT(2, min_length("0011", 1));
    CHECK_INT(3, min_length("0000000111", 1));
    CHECK_INT(7, min_length("0000000", 0));
}
