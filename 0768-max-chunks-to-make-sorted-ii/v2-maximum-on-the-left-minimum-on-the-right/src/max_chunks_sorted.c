#include "max_chunks_sorted.h"

#include <stdlib.h>

#include "util.h"

int max_chunks_to_sorted(const int *arr, int n) {
    int *min = copy_ints(arr, n), chunks = 1; /* smallest number from each index on */
    for (int i = n - 2; i >= 0; i--) min[i] = imin(min[i], min[i + 1]);
    for (int i = 0, max = arr[0]; i < n - 1; i++) {
        max = imax(max, arr[i]);
        chunks += max <= min[i + 1];
    }
    free(min);
    return chunks;
}
