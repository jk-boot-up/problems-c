//// h
/*
 * A move adds 1 to a number or subtracts 1 from it. Returns the fewest moves to make all n numbers equal. Version 2 uses
 * rand().
 */
int min_moves2(const int *nums, int n);
//// v1
int min_moves2(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), moves = 0;
    sort_ints(sorted, n);
    for (int l = 0, r = n - 1; l < r; l++, r--) moves += sorted[r] - sorted[l];
    free(sorted);
    return moves;
}
//// v2
/* Changes the order of the numbers and returns the one that belongs to index k in sorted order. */
static int quickselect(int *a, int n, int k) {
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int pivot = a[lo + rand() % (hi - lo + 1)], less = lo, more = hi;
        for (int i = lo; i <= more;) {
            if (a[i] < pivot) swap_int(&a[i++], &a[less++]);
            else if (a[i] > pivot) swap_int(&a[i], &a[more--]);
            else i++;
        }
        if (k < less) hi = less - 1;
        else if (k > more) lo = more + 1;
        else break;
    }
    return a[k];
}

int min_moves2(const int *nums, int n) {
    int *copy = copy_ints(nums, n), median = quickselect(copy, n, n / 2);
    long long moves = 0;
    for (int i = 0; i < n; i++) moves += llabs((long long)nums[i] - median);
    free(copy);
    return (int)moves;
}
//// sub
**O(1)** — besides sorting. => **O(n)** — the sorted copy.
**O(1)** — in place. => **O(n)** — the copy that is partitioned.
//// test
TEST(examples) {
    CHECK_INT(2, min_moves2(INTS(1, 2, 3)));
    CHECK_INT(16, min_moves2(INTS(1, 10, 2, 9)));
    CHECK_INT(0, min_moves2(INTS(5)));
    CHECK_INT(14, min_moves2(INTS(1, 0, 0, 8, 6)));
}

TEST(many_numbers) {
    int nums[501];
    for (int i = 0; i < 501; i++) nums[i] = i * 7 % 501; /* all numbers from 0 to 500 */
    CHECK_INT(250 * 251, min_moves2(nums, 501));
}
