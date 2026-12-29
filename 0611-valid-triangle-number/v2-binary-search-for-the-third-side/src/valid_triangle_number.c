#include "valid_triangle_number.h"

#include <stdlib.h>

#include "util.h"

int triangle_number(const int *nums, int n) {
    int *a = copy_ints(nums, n), total = 0;
    sort_ints(a, n);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int lo = j + 1, hi = n;
            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;
                if (a[mid] < a[i] + a[j]) lo = mid + 1; else hi = mid;
            }
            total += lo - j - 1;
        }
    }
    free(a);
    return total;
}
