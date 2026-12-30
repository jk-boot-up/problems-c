//// h
/* Returns the length of the longest contiguous part that occurs in both arrays. */
int find_length(const int *nums1, int m, const int *nums2, int n);
//// v1
int find_length(const int *nums1, int m, const int *nums2, int n) {
    int *length = xcalloc((size_t)n + 1, sizeof *length), best = 0; /* length[j + 1] belongs to nums2[j] */
    for (int i = 0; i < m; i++) {
        for (int j = n - 1; j >= 0; j--) {
            length[j + 1] = nums1[i] == nums2[j] ? length[j] + 1 : 0;
            best = imax(best, length[j + 1]);
        }
    }
    free(length);
    return best;
}
//// v2
#define MOD ((1LL << 31) - 1)
#define BASE 1000003LL

/* Returns the hash values of all n - length + 1 windows. The caller frees them. */
static long long *hashes(const int *a, int n, int length) {
    long long *out = xmalloc((size_t)(n - length + 1) * sizeof *out), hash = 0, top = 1;
    for (int i = 1; i < length; i++) top = top * BASE % MOD;
    for (int i = 0; i < n; i++) {
        if (i >= length) hash = (hash + MOD - (a[i - length] + 1) * top % MOD) % MOD;
        hash = (hash * BASE + a[i] + 1) % MOD;
        if (i >= length - 1) out[i - length + 1] = hash;
    }
    return out;
}

static bool common(const int *a, int m, const int *b, int n, int length) {
    long long *ha = hashes(a, m, length), *hb = hashes(b, n, length);
    HashMap start = {0}; /* hash value -> first window of a */
    bool found = false;
    for (int i = m - length; i >= 0; i--) map_put(&start, ha[i], i);
    for (int j = 0; j + length <= n && !found; j++) {
        const long long *i = map_find(&start, hb[j]);
        found = i && memcmp(a + *i, b + j, (size_t)length * sizeof *a) == 0;
    }
    map_free(&start);
    free(ha);
    free(hb);
    return found;
}

int find_length(const int *nums1, int m, const int *nums2, int n) {
    int lo = 0, hi = imin(m, n);
    while (lo < hi) {
        int length = lo + (hi - lo + 1) / 2;
        if (common(nums1, m, nums2, n, length)) lo = length; else hi = length - 1;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(3, find_length(INTS(1, 2, 3, 2, 1), INTS(3, 2, 1, 4, 7)));
    CHECK_INT(5, find_length(INTS(0, 0, 0, 0, 0), INTS(0, 0, 0, 0, 0)));
    CHECK_INT(0, find_length(INTS(1), INTS(2)));
    CHECK_INT(2, find_length(INTS(0, 1, 1, 1, 1), INTS(1, 0, 1, 0, 1)));
}
