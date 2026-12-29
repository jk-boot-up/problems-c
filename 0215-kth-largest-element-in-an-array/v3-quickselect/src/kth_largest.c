#include "kth_largest.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"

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
