//// h
/* Returns the length of the longest contiguous part in which the largest and the smallest number differ by at most limit. */
int longest_subarray(const int *nums, int n, int limit);
//// v1
int longest_subarray(const int *nums, int n, int limit) {
    int best = 0;
    for (int start = 0; start < n; start++) {
        int low = nums[start], high = nums[start], end = start;
        for (; end < n; end++) {
            low = imin(low, nums[end]);
            high = imax(high, nums[end]);
            if (high - low > limit) break;
        }
        best = imax(best, end - start);
    }
    return best;
}
//// v2
/* Index of the first number that is at least x. */
static int lower_bound(const int *a, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

int longest_subarray(const int *nums, int n, int limit) {
    int *window = xmalloc((size_t)n * sizeof *window), size = 0, left = 0, best = 0; /* sorted */
    for (int right = 0; right < n; right++) {
        int at = lower_bound(window, size, nums[right]);
        memmove(window + at + 1, window + at, (size_t)(size++ - at) * sizeof *window);
        window[at] = nums[right];
        while (window[size - 1] - window[0] > limit) {
            at = lower_bound(window, size, nums[left++]);
            memmove(window + at, window + at + 1, (size_t)(--size - at) * sizeof *window);
        }
        best = imax(best, size);
    }
    free(window);
    return best;
}
//// v3
int longest_subarray(const int *nums, int n, int limit) {
    size_t size = (size_t)n * sizeof(int);
    int *max_queue = xmalloc(size), *min_queue = xmalloc(size); /* falling and rising numbers of the window */
    int max_head = 0, max_tail = 0, min_head = 0, min_tail = 0, lo = 0, best = 0;
    for (int hi = 0; hi < n; hi++) {
        while (max_tail > max_head && max_queue[max_tail - 1] < nums[hi]) max_tail--;
        while (min_tail > min_head && min_queue[min_tail - 1] > nums[hi]) min_tail--;
        max_queue[max_tail++] = min_queue[min_tail++] = nums[hi];
        while (max_queue[max_head] - min_queue[min_head] > limit) {
            if (max_queue[max_head] == nums[lo]) max_head++;
            if (min_queue[min_head] == nums[lo]) min_head++;
            lo++;
        }
        best = imax(best, hi - lo + 1);
    }
    free(max_queue);
    free(min_queue);
    return best;
}
//// sub
A TreeMap knows the smallest and the largest number of the window. => A sorted array shows the smallest and the largest number of the window at its ends.
Add the right number with its count. While the largest and smallest keys differ too much, => Insert the right number at its sorted place. While the last and the first entry differ too much,
one insertion and one removal per number. => one binary search each for inserting and removing a number; `memmove` also shifts entries, which is fast in practice but O(n²) in the worst case.
//// test
TEST(examples) {
    CHECK_INT(2, longest_subarray(INTS(8, 2, 4, 7), 4));
    CHECK_INT(4, longest_subarray(INTS(10, 1, 2, 4, 7, 2), 5));
    CHECK_INT(3, longest_subarray(INTS(4, 2, 2, 2, 4, 4, 2, 2), 0));
    CHECK_INT(1, longest_subarray(INTS(5), 0));
}
