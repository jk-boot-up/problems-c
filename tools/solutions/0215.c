//// h
/* Returns the k-th largest value (k = 1 is the largest), counting equal values separately. */
int find_kth_largest(const int *nums, int n, int k);
//// v1
int find_kth_largest(const int *nums, int n, int k) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    int kth = a[n - k];
    free(a);
    return kth;
}
//// v2
int find_kth_largest(const int *nums, int n, int k) {
    Heap heap = {0}; /* the k largest values so far, the smallest of them on top */
    for (int i = 0; i < n; i++) {
        heap_push(&heap, nums[i], 0, 0);
        if (heap.len > k) heap_pop(&heap);
    }
    int kth = (int)heap_top(&heap).key;
    heap_free(&heap);
    return kth;
}
//// v3
int find_kth_largest(const int *nums, int n, int k) {
    int *a = copy_ints(nums, n);
    int target = n - k, lo = 0, hi = n - 1, pivot;
    while (true) {
        pivot = a[lo + rand() % (hi - lo + 1)];
        int lt = lo, i = lo, gt = hi; /* a[lo..lt-1] < pivot, a[lt..i-1] == pivot, a[gt+1..hi] > pivot */
        while (i <= gt) {
            if (a[i] < pivot) swap_int(&a[lt++], &a[i++]);
            else if (a[i] > pivot) swap_int(&a[i], &a[gt--]);
            else i++;
        }
        if (target < lt) hi = lt - 1;
        else if (target > gt) lo = gt + 1;
        else break;
    }
    free(a);
    return pivot;
}
//// test
TEST(examples) {
    CHECK_INT(5, find_kth_largest(INTS(3, 2, 1, 5, 6, 4), 2));
    CHECK_INT(4, find_kth_largest(INTS(3, 2, 3, 1, 2, 4, 5, 5, 6), 4));
}

TEST(duplicates) {
    CHECK_INT(1, find_kth_largest(INTS(1, 1, 1, 1), 3));
}

TEST(random_against_sort) {
    int a[2000], sorted[2000], ks[] = {1, 7, 1000, 2000};
    srand(3);
    for (int i = 0; i < 2000; i++) a[i] = sorted[i] = rand() % 200 - 100;
    sort_ints(sorted, 2000);
    for (int i = 0; i < 4; i++) CHECK_INT(sorted[2000 - ks[i]], find_kth_largest(a, 2000, ks[i]));
}
