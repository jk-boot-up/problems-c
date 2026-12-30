//// h
/*
 * Writes the start indices of three windows of length k that do not overlap and have the largest total sum to out; if there
 * are several choices, the alphabetically first one. n is at least 3 * k, and all numbers are positive.
 */
void max_sum_of_three_subarrays(const int *nums, int n, int k, int out[3]);
//// v1
void max_sum_of_three_subarrays(const int *nums, int n, int k, int out[3]) {
    int w = n - k + 1, sum = 0, most = 0; /* w: number of windows */
    int *sums = xmalloc((size_t)w * sizeof *sums);
    int *left = xcalloc((size_t)w, sizeof *left), *right = xmalloc((size_t)w * sizeof *right); /* best window up to / from i */
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        if (i >= k) sum -= nums[i - k];
        if (i >= k - 1) sums[i - k + 1] = sum;
    }
    for (int i = 1; i < w; i++) left[i] = sums[i] > sums[left[i - 1]] ? i : left[i - 1];
    right[w - 1] = w - 1;
    for (int i = w - 2; i >= 0; i--) right[i] = sums[i] >= sums[right[i + 1]] ? i : right[i + 1];
    for (int middle = k; middle + k < w; middle++) {
        int l = left[middle - k], r = right[middle + k], total = sums[l] + sums[middle] + sums[r];
        if (total <= most) continue;
        most = total;
        out[0] = l;
        out[1] = middle;
        out[2] = r;
    }
    free(sums);
    free(left);
    free(right);
}
//// v2
void max_sum_of_three_subarrays(const int *nums, int n, int k, int out[3]) {
    int a = 0, b = 0, c = 0, one = 0, two = 0, three = 0; /* sums of the windows; best sums of one, two and three */
    int first = 0, pair[2] = {0, k};
    for (int i = 0; i + 2 * k < n; i++) {
        a += nums[i];
        b += nums[i + k];
        c += nums[i + 2 * k];
        if (i < k - 1) continue;
        int s = i - k + 1;
        if (a > one) {
            one = a;
            first = s;
        }
        if (one + b > two) {
            two = one + b;
            pair[0] = first;
            pair[1] = s + k;
        }
        if (two + c > three) {
            three = two + c;
            out[0] = pair[0];
            out[1] = pair[1];
            out[2] = s + 2 * k;
        }
        a -= nums[s];
        b -= nums[s + k];
        c -= nums[s + 2 * k];
    }
}
//// test
TEST(examples) {
    int out[3];
    max_sum_of_three_subarrays(INTS(1, 2, 1, 2, 6, 7, 5, 1), 2, out);
    CHECK_ARR(out, 3, 0, 3, 5);
    max_sum_of_three_subarrays(INTS(1, 2, 1, 2, 1, 2, 1, 2, 1), 2, out);
    CHECK_ARR(out, 3, 0, 2, 4);
    max_sum_of_three_subarrays(INTS(1, 9, 2, 8, 7), 1, out);
    CHECK_ARR(out, 3, 1, 3, 4);
}
