#include "longest_fibonacci_subsequence.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int len_longest_fib_subseq(const int *arr, int n) {
    int (*length)[n] = xcalloc((size_t)n, sizeof *length), best = 0; /* length[j][k]: ending with arr[j] and arr[k] */
    for (int k = 2; k < n; k++) {
        for (int i = 0, j = k - 1; i < j;) {
            int sum = arr[i] + arr[j];
            if (sum < arr[k]) {
                i++;
            } else if (sum > arr[k]) {
                j--;
            } else {
                length[j][k] = imax(2, length[i][j]) + 1;
                best = imax(best, length[j][k]);
                i++;
                j--;
            }
        }
    }
    free(length);
    return best;
}
