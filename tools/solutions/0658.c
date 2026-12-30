//// h
/* arr is sorted. Returns the k numbers closest to x in ascending order; if two are equally close, the smaller one wins. */
Vec find_closest_elements(const int *arr, int n, int k, int x);
//// v1
typedef struct {
    int distance, value;
} Item;

static int by_distance(const void *a, const void *b) {
    const Item *p = a, *q = b;
    if (p->distance != q->distance) return p->distance < q->distance ? -1 : 1;
    return cmp_int(&p->value, &q->value);
}

Vec find_closest_elements(const int *arr, int n, int k, int x) {
    Item *items = xmalloc((size_t)n * sizeof *items);
    for (int i = 0; i < n; i++) items[i] = (Item){abs(arr[i] - x), arr[i]};
    qsort(items, (size_t)n, sizeof *items, by_distance);
    Vec closest = {0};
    for (int i = 0; i < k; i++) vec_push(&closest, items[i].value);
    sort_ints(closest.data, closest.len);
    free(items);
    return closest;
}
//// v2
Vec find_closest_elements(const int *arr, int n, int k, int x) {
    int left = 0, right = n - 1;
    while (right - left >= k) {
        if (abs(arr[left] - x) > abs(arr[right] - x)) left++;
        else right--;
    }
    return vec_copy(arr + left, k);
}
//// v3
Vec find_closest_elements(const int *arr, int n, int k, int x) {
    int lo = 0, hi = n - k;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (x - arr[mid] > arr[mid + k] - x) lo = mid + 1; else hi = mid;
    }
    return vec_copy(arr + lo, k);
}
//// sub
Because the sort is stable and the array is ascending, this happens by itself. => `qsort` may put equal entries in any order, so the comparison function must look at the numbers, too.
//// test
TEST(examples) {
    CHECK_VEC("[1,2,3,4]", find_closest_elements(INTS(1, 2, 3, 4, 5), 4, 3));
    CHECK_VEC("[1,1,2,3]", find_closest_elements(INTS(1, 1, 2, 3, 4, 5), 4, -1));
    CHECK_VEC("[3,4]", find_closest_elements(INTS(1, 3, 4, 8), 2, 5));
}
