//// h
/* Writes the medians of all n - k + 1 windows of k neighbouring numbers to medians. */
void median_sliding_window(const int *nums, int n, int k, double *medians);
//// v1
/* Returns the index of the first of the sorted values that is at least x. */
static int lower_bound(const int *sorted, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (sorted[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

void median_sliding_window(const int *nums, int n, int k, double *medians) {
    int *window = xmalloc((size_t)k * sizeof *window), size = 0;
    for (int i = 0; i < n; i++) {
        if (i >= k) {
            int *old = window + lower_bound(window, size, nums[i - k]);
            memmove(old, old + 1, (size_t)(window + --size - old) * sizeof *old);
        }
        int *at = window + lower_bound(window, size, nums[i]);
        memmove(at + 1, at, (size_t)(window + size++ - at) * sizeof *at);
        *at = nums[i];
        if (i >= k - 1) medians[i - k + 1] = ((double)window[(k - 1) / 2] + window[k / 2]) / 2;
    }
    free(window);
}
//// v2
/* A heap of slots. Slot i % k holds number i, since number i - k has left the window by then. */
typedef struct {
    int *slots, len;
    const int *value; /* of each slot */
    int *place;       /* of each slot in its heap */
    bool largest_first;
} Half;

static bool comes_first(const Half *h, int a, int b) {
    return h->largest_first ? h->value[a] > h->value[b] : h->value[a] < h->value[b];
}

static void set(Half *h, int i, int slot) {
    h->slots[i] = slot;
    h->place[slot] = i;
}

/* Fills the hole at i with the slot, moving it up or down as far as needed. */
static void fill(Half *h, int i, int slot) {
    for (; i > 0 && comes_first(h, slot, h->slots[(i - 1) / 2]); i = (i - 1) / 2) set(h, i, h->slots[(i - 1) / 2]);
    for (int child; (child = 2 * i + 1) < h->len; i = child) {
        if (child + 1 < h->len && comes_first(h, h->slots[child + 1], h->slots[child])) child++;
        if (!comes_first(h, h->slots[child], slot)) break;
        set(h, i, h->slots[child]);
    }
    set(h, i, slot);
}

static void add(Half *h, int slot) {
    h->len++;
    fill(h, h->len - 1, slot);
}

/* Removes the slot at place i of the heap and returns it. */
static int take(Half *h, int i) {
    int slot = h->slots[i], last = h->slots[--h->len];
    if (i < h->len) fill(h, i, last);
    return slot;
}

void median_sliding_window(const int *nums, int n, int k, double *medians) {
    size_t size = ((size_t)k + 1) * sizeof(int);
    int *value = xmalloc(size), *place = xmalloc(size);
    Half low = {xmalloc(size), 0, value, place, true}, high = {xmalloc(size), 0, value, place, false};
    for (int i = 0; i < n; i++) {
        int slot = i % k;
        if (i >= k) {
            int at = place[slot];
            take(at < low.len && low.slots[at] == slot ? &low : &high, at);
        }
        value[slot] = nums[i];
        add(&low, slot);
        add(&high, take(&low, 0));
        while (low.len < high.len) add(&low, take(&high, 0));
        if (i < k - 1) continue;
        long long middle = value[low.slots[0]];
        medians[i - k + 1] = k % 2 == 1 ? (double)middle : (double)(middle + value[high.slots[0]]) / 2;
    }
    free(low.slots);
    free(high.slots);
    free(value);
    free(place);
}
//// sub
in two sorted sets; => in two heaps;
but a `TreeSet` of indices ordered by value can. => but one that stores the place of every element can.
a constant number of set operations => a constant number of heap operations
both sets => both heaps
//// test
static void check(const double *expected, const int *nums, int n, int k) {
    double medians[16];
    median_sliding_window(nums, n, k, medians);
    for (int i = 0; i <= n - k; i++) CHECK_NEAR(expected[i], medians[i]);
}

TEST(examples) {
    check((double[]){1, -1, -1, 3, 5, 6}, INTS(1, 3, -1, -3, 5, 3, 6, 7), 3);
    check((double[]){2, 3, 3, 3, 2, 3, 2}, INTS(1, 2, 3, 4, 2, 3, 1, 4, 2), 3);
    check((double[]){2147483647.0}, INTS(2147483647, 2147483647), 2);
    check((double[]){1.5, 2.5, 3.5}, INTS(1, 2, 3, 4), 2);
    check((double[]){5, 1, 9}, INTS(5, 1, 9), 1);
}

TEST(matches_sorting) {
    int nums[400], window[9];
    double medians[400];
    unsigned seed = 11;
    for (int i = 0; i < 400; i++) {
        seed = seed * 1103515245u + 12345u;
        nums[i] = (int)(seed / 65536 % 40) - 20;
    }
    for (int k = 1; k <= 9; k++) {
        median_sliding_window(nums, 400, k, medians);
        for (int i = 0; i + k <= 400; i++) {
            memcpy(window, nums + i, (size_t)k * sizeof *window);
            sort_ints(window, k);
            CHECK_NEAR((window[(k - 1) / 2] + window[k / 2]) / 2.0, medians[i]);
        }
    }
}
