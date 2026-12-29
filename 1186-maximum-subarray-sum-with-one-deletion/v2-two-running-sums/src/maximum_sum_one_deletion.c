#include "maximum_sum_one_deletion.h"

#include "util.h"

int maximum_sum(const int *arr, int n) {
    int full = arr[0], cut = arr[0], best = arr[0]; /* best sums ending here, without and with a deletion */
    for (int i = 1; i < n; i++) {
        cut = imax(full, cut + arr[i]);
        full = imax(full, 0) + arr[i];
        best = imax(best, imax(full, cut));
    }
    return best;
}
