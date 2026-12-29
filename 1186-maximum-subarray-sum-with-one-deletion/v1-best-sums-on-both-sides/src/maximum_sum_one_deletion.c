#include "maximum_sum_one_deletion.h"

#include <stdlib.h>

#include "util.h"

int maximum_sum(const int *arr, int n) {
    int *end = copy_ints(arr, n), *start = copy_ints(arr, n), best = arr[0]; /* best sums ending and starting here */
    for (int i = 1; i < n; i++) {
        end[i] += imax(0, end[i - 1]);
        best = imax(best, end[i]);
    }
    for (int i = n - 2; i >= 0; i--) start[i] += imax(0, start[i + 1]);
    for (int i = 1; i < n - 1; i++) best = imax(best, end[i - 1] + start[i + 1]);
    free(end);
    free(start);
    return best;
}
