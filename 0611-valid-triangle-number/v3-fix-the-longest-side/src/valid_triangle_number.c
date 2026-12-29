#include "valid_triangle_number.h"

#include <stdlib.h>

#include "util.h"

int triangle_number(const int *nums, int n) {
    int *a = copy_ints(nums, n), total = 0;
    sort_ints(a, n);
    for (int c = n - 1; c >= 2; c--) {
        for (int lo = 0, hi = c - 1; lo < hi;) {
            if (a[lo] + a[hi] > a[c]) {
                total += hi - lo; /* also with every larger lo */
                hi--;
            } else {
                lo++;
            }
        }
    }
    free(a);
    return total;
}
