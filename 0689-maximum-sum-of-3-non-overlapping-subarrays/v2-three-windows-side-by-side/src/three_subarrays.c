#include "three_subarrays.h"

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
