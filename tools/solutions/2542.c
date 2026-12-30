//// h
/* Chooses k indices; the score is the sum of their nums1 times the smallest of their nums2. Returns the best score. */
long long max_score(const int *nums1, const int *nums2, int n, int k);
//// v1
static long long best(const int *a, const int *b, int n, int i, int left, long long sum, int least) {
    if (left == 0) return sum * least;
    if (i == n) return -1;
    long long take = best(a, b, n, i + 1, left - 1, sum + a[i], imin(least, b[i]));
    return lmax(take, best(a, b, n, i + 1, left, sum, least));
}

long long max_score(const int *nums1, const int *nums2, int n, int k) {
    return best(nums1, nums2, n, 0, k, 0, INT_MAX);
}
//// v2
typedef struct {
    int factor; /* from nums2 */
    int value;  /* from nums1 */
} Item;

long long max_score(const int *nums1, const int *nums2, int n, int k) {
    Item *items = xmalloc((size_t)n * sizeof *items);
    for (int i = 0; i < n; i++) items[i] = (Item){nums2[i], nums1[i]};
    qsort(items, (size_t)n, sizeof *items, cmp_first);
    Heap heap = {0}; /* the k largest values so far, the smallest of them on top */
    long long sum = 0, best = 0;
    for (int i = n - 1; i >= 0; i--) { /* from the largest factor to the smallest */
        heap_push(&heap, items[i].value, 0, 0);
        sum += items[i].value;
        if (heap.len > k) sum -= heap_pop(&heap).key;
        if (heap.len == k) best = lmax(best, sum * items[i].factor);
    }
    heap_free(&heap);
    free(items);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(12, max_score((int[]){1, 3, 3, 2}, (int[]){2, 1, 3, 4}, 4, 3));
    CHECK_INT(30, max_score((int[]){4, 2, 3, 1, 1}, (int[]){7, 5, 10, 9, 6}, 5, 1));
}
