//// h
/* Two arrays; the object keeps copies of them. Release it with find_sum_pairs_free. */
typedef struct FindSumPairs FindSumPairs;

FindSumPairs *find_sum_pairs_create(const int *nums1, int m, const int *nums2, int n);
/* Adds val to nums2[index]. */
void find_sum_pairs_add(FindSumPairs *p, int index, int val);
/* Returns the number of pairs (i, j) with nums1[i] + nums2[j] == total. */
int find_sum_pairs_count(const FindSumPairs *p, int total);
void find_sum_pairs_free(FindSumPairs *p);
//// v1
struct FindSumPairs {
    int *nums1, *nums2, m, n;
};

FindSumPairs *find_sum_pairs_create(const int *nums1, int m, const int *nums2, int n) {
    FindSumPairs *p = xmalloc(sizeof *p);
    *p = (FindSumPairs){copy_ints(nums1, m), copy_ints(nums2, n), m, n};
    return p;
}

void find_sum_pairs_add(FindSumPairs *p, int index, int val) { p->nums2[index] += val; }

int find_sum_pairs_count(const FindSumPairs *p, int total) {
    int pairs = 0;
    for (int i = 0; i < p->m; i++) {
        for (int j = 0; j < p->n; j++) pairs += p->nums1[i] + p->nums2[j] == total;
    }
    return pairs;
}

void find_sum_pairs_free(FindSumPairs *p) {
    free(p->nums1);
    free(p->nums2);
    free(p);
}
//// v2
struct FindSumPairs {
    int *nums1, *nums2, m;
    HashMap count; /* how often each value occurs in nums2 */
};

FindSumPairs *find_sum_pairs_create(const int *nums1, int m, const int *nums2, int n) {
    FindSumPairs *p = xcalloc(1, sizeof *p);
    p->nums1 = copy_ints(nums1, m);
    p->nums2 = copy_ints(nums2, n);
    p->m = m;
    for (int i = 0; i < n; i++) ++*map_at(&p->count, nums2[i]);
    return p;
}

void find_sum_pairs_add(FindSumPairs *p, int index, int val) {
    --*map_at(&p->count, p->nums2[index]);
    p->nums2[index] += val;
    ++*map_at(&p->count, p->nums2[index]);
}

int find_sum_pairs_count(const FindSumPairs *p, int total) {
    int pairs = 0;
    for (int i = 0; i < p->m; i++) pairs += (int)map_get(&p->count, total - p->nums1[i], 0);
    return pairs;
}

void find_sum_pairs_free(FindSumPairs *p) {
    free(p->nums1);
    free(p->nums2);
    map_free(&p->count);
    free(p);
}
//// sub
**O(1)** — besides the given arrays. => **O(m + n)** — the copies of the arrays.
**O(n)** — the counts of `nums2`. => **O(m + n)** — the copies of the arrays and the counts of `nums2`.
//// test
TEST(examples) {
    FindSumPairs *p = find_sum_pairs_create(INTS(1, 1, 2, 2, 2, 3), INTS(1, 4, 5, 2, 5, 4));
    CHECK_INT(8, find_sum_pairs_count(p, 7));
    find_sum_pairs_add(p, 3, 2);
    CHECK_INT(2, find_sum_pairs_count(p, 8));
    CHECK_INT(1, find_sum_pairs_count(p, 4));
    find_sum_pairs_add(p, 0, 1);
    find_sum_pairs_add(p, 1, 1);
    CHECK_INT(11, find_sum_pairs_count(p, 7));
    find_sum_pairs_free(p);
}
