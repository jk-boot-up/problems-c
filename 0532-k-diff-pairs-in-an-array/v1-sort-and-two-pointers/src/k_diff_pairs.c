#include "k_diff_pairs.h"

#include <stdlib.h>

#include "util.h"

int find_pairs(const int *nums, int n, int k) {
    int *a = copy_ints(nums, n), pairs = 0;
    sort_ints(a, n);
    for (int l = 0, r = 1; r < n;) {
        if (l == r || a[r] - a[l] < k) {
            r++;
        } else if (a[r] - a[l] > k) {
            l++;
        } else {
            pairs++;
            do l++; while (l < n && a[l] == a[l - 1]);
            r = imax(r, l);
        }
    }
    free(a);
    return pairs;
}
