//// h
/* Knows the k-th largest of all numbers so far. Release it with kth_largest_free. */
typedef struct KthLargest KthLargest;

/* n may be k - 1, but not smaller. */
KthLargest *kth_largest_create(int k, const int *nums, int n);
/* Adds a number and returns the k-th largest one. */
int kth_largest_add(KthLargest *s, int val);
void kth_largest_free(KthLargest *s);
//// v1
struct KthLargest {
    int k;
    Vec sorted;
};

KthLargest *kth_largest_create(int k, const int *nums, int n) {
    KthLargest *s = xmalloc(sizeof *s);
    *s = (KthLargest){k, vec_copy(nums, n)};
    sort_ints(s->sorted.data, n);
    return s;
}

int kth_largest_add(KthLargest *s, int val) {
    int lo = 0, hi = s->sorted.len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (s->sorted.data[mid] < val) lo = mid + 1; else hi = mid;
    }
    vec_push(&s->sorted, val); /* makes room; now shift the larger values */
    int *data = s->sorted.data, len = s->sorted.len;
    memmove(data + lo + 1, data + lo, (size_t)(len - 1 - lo) * sizeof *data);
    data[lo] = val;
    return data[len - s->k];
}

void kth_largest_free(KthLargest *s) {
    vec_free(&s->sorted);
    free(s);
}
//// v2
struct KthLargest {
    int k;
    Heap heap; /* the k largest numbers, the smallest of them on top */
};

KthLargest *kth_largest_create(int k, const int *nums, int n) {
    KthLargest *s = xcalloc(1, sizeof *s);
    s->k = k;
    for (int i = 0; i < n; i++) kth_largest_add(s, nums[i]);
    return s;
}

int kth_largest_add(KthLargest *s, int val) {
    heap_push(&s->heap, val, 0, 0);
    if (s->heap.len > s->k) heap_pop(&s->heap);
    return (int)heap_top(&s->heap).key;
}

void kth_largest_free(KthLargest *s) {
    heap_free(&s->heap);
    free(s);
}
//// test
TEST(example) {
    KthLargest *s = kth_largest_create(3, INTS(4, 5, 8, 2));
    CHECK_INT(4, kth_largest_add(s, 3));
    CHECK_INT(5, kth_largest_add(s, 5));
    CHECK_INT(5, kth_largest_add(s, 10));
    CHECK_INT(8, kth_largest_add(s, 9));
    CHECK_INT(8, kth_largest_add(s, 4));
    kth_largest_free(s);
}
