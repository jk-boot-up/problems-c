//// h
/* Sorts nums in ascending order. */
void sort_array(int *nums, int n);
//// v1
static void sift_down(int *a, int i, int n) {
    while (true) {
        int largest = i, l = 2 * i + 1, r = l + 1;
        if (l < n && a[l] > a[largest]) largest = l;
        if (r < n && a[r] > a[largest]) largest = r;
        if (largest == i) return;
        swap_int(&a[i], &a[largest]);
        i = largest;
    }
}

void sort_array(int *nums, int n) {
    for (int i = n / 2 - 1; i >= 0; i--) sift_down(nums, i, n);
    for (int end = n - 1; end > 0; end--) {
        swap_int(&nums[0], &nums[end]);
        sift_down(nums, 0, end);
    }
}
//// v2
/* Sorts a[lo..hi]; buf has room for the whole array. */
static void sort(int *a, int *buf, int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    sort(a, buf, lo, mid);
    sort(a, buf, mid + 1, hi);
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) buf[k++] = a[i] <= a[j] ? a[i++] : a[j++];
    while (i <= mid) buf[k++] = a[i++];
    while (j <= hi) buf[k++] = a[j++];
    memcpy(a + lo, buf + lo, (size_t)(hi - lo + 1) * sizeof *a);
}

void sort_array(int *nums, int n) {
    int *buf = xmalloc((size_t)n * sizeof *buf);
    sort(nums, buf, 0, n - 1);
    free(buf);
}
//// test
TEST(examples) {
    int one[] = {5, 2, 3, 1}, two[] = {5, 1, 1, 2, 0, 0};
    sort_array(one, 4);
    CHECK_ARR(one, 4, 1, 2, 3, 5);
    sort_array(two, 6);
    CHECK_ARR(two, 6, 0, 0, 1, 1, 2, 5);
}

TEST(random) {
    enum { N = 5000 };
    static int a[N], expected[N];
    unsigned seed = 5;
    for (int i = 0; i < N; i++) {
        seed = seed * 1103515245u + 12345u;
        a[i] = expected[i] = (int)(seed / 65536 % 100000) - 50000;
    }
    sort_ints(expected, N);
    sort_array(a, N);
    CHECK(memcmp(a, expected, sizeof a) == 0);
}
