#include "max_chunks_sorted.h"

#include <stdlib.h>

#include "util.h"

int max_chunks_to_sorted(const int *arr, int n) {
    int *sorted = copy_ints(arr, n), chunks = 0;
    sort_ints(sorted, n);
    long long difference = 0; /* of the sums so far */
    for (int i = 0; i < n; i++) {
        difference += arr[i] - sorted[i];
        chunks += difference == 0;
    }
    free(sorted);
    return chunks;
}
