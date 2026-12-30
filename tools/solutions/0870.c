//// h
/*
 * Writes the n numbers of nums1 to out in an order in which as many as possible are larger than the number of nums2 at the
 * same index.
 */
void advantage_count(const int *nums1, const int *nums2, int n, int *out);
//// v1
void advantage_count(const int *nums1, const int *nums2, int n, int *out) {
    int *own = copy_ints(nums1, n), size = n; /* the numbers that are left, sorted */
    sort_ints(own, n);
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = size; /* search the first number above nums2[i] */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (own[mid] > nums2[i]) hi = mid; else lo = mid + 1;
        }
        int at = lo < size ? lo : 0;
        out[i] = own[at];
        memmove(own + at, own + at + 1, (size_t)(--size - at) * sizeof *own);
    }
    free(own);
}
//// v2
void advantage_count(const int *nums1, const int *nums2, int n, int *out) {
    int *own = copy_ints(nums1, n), (*opponents)[2] = xmalloc((size_t)n * sizeof *opponents); /* {number, index} */
    for (int i = 0; i < n; i++) {
        opponents[i][0] = nums2[i];
        opponents[i][1] = i;
    }
    sort_ints(own, n);
    qsort(opponents, (size_t)n, sizeof *opponents, cmp_first);
    for (int k = n - 1, small = 0, large = n - 1; k >= 0; k--) {
        out[opponents[k][1]] = own[large] > opponents[k][0] ? own[large--] : own[small++];
    }
    free(own);
    free(opponents);
}
//// sub
Smallest winner from a sorted map => Smallest winner from a sorted array
**TreeMap as a multiset.** `higherKey` finds the cheapest winner; if there is none, => **Sorted numbers.** A binary search finds the cheapest winner, and `memmove` closes the gap it leaves; if there is none,
**O(n log n)** — tree operations per element. => **O(n²)** — in the worst case: each search takes O(log n), but closing the gap can move up to `n` numbers.
**O(n)** — the map. => **O(n)** — the sorted copy.
//// test
static void check(int wins, const int *a, const int *b, int n) {
    int out[8], count = 0, *x = copy_ints(a, n);
    advantage_count(a, b, n, out);
    for (int i = 0; i < n; i++) count += out[i] > b[i];
    CHECK_INT(wins, count);
    sort_ints(x, n);
    sort_ints(out, n);
    for (int i = 0; i < n; i++) CHECK_INT(x[i], out[i]);
    free(x);
}

TEST(examples) {
    check(4, (int[]){2, 7, 11, 15}, INTS(1, 10, 4, 11));
    check(3, (int[]){12, 24, 8, 32}, INTS(13, 25, 32, 11));
    check(0, (int[]){1, 1}, INTS(1, 1));
    check(2, (int[]){2, 0, 4, 1, 2}, INTS(9, 3, 0, 9, 9));
}
