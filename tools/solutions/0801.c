//// h
/*
 * The numbers with the same index may be swapped between both arrays of length n. Returns the fewest swaps after which both
 * rise strictly; this is always possible. All numbers are >= 0.
 */
int min_swap(const int *nums1, const int *nums2, int n);
//// v1
/* Returns the fewest swaps from index i on, or more than n; last_a and last_b stand before it. */
static int swaps(const int *a, const int *b, int n, int i, int last_a, int last_b) {
    if (i == n) return 0;
    int best = n + 1;
    if (a[i] > last_a && b[i] > last_b) best = swaps(a, b, n, i + 1, a[i], b[i]);
    if (b[i] > last_a && a[i] > last_b) best = imin(best, 1 + swaps(a, b, n, i + 1, b[i], a[i]));
    return best;
}

int min_swap(const int *nums1, const int *nums2, int n) { return swaps(nums1, nums2, n, 0, -1, -1); }
//// v2
int min_swap(const int *nums1, const int *nums2, int n) {
    int keep = 0, swap = 1; /* fewest swaps up to here if the last pair is not swapped, and if it is */
    for (int i = 1; i < n; i++) {
        int next_keep = n, next_swap = n;
        if (nums1[i] > nums1[i - 1] && nums2[i] > nums2[i - 1]) {
            next_keep = keep;
            next_swap = swap + 1;
        }
        if (nums1[i] > nums2[i - 1] && nums2[i] > nums1[i - 1]) {
            next_keep = imin(next_keep, swap);
            next_swap = imin(next_swap, keep + 1);
        }
        keep = next_keep;
        swap = next_swap;
    }
    return imin(keep, swap);
}
//// test
TEST(examples) {
    CHECK_INT(1, min_swap((int[]){1, 3, 5, 4}, INTS(1, 2, 3, 7)));
    CHECK_INT(1, min_swap((int[]){0, 3, 5, 8, 9}, INTS(2, 1, 4, 6, 9)));
    CHECK_INT(0, min_swap((int[]){1, 2}, INTS(1, 2)));
}
