#include "max_chunks_to_sorted.h"

#include "util.h"

int max_chunks_to_sorted(const int *arr, int n) {
    int max = 0, chunks = 0;
    for (int i = 0; i < n; i++) {
        max = imax(max, arr[i]);
        chunks += max == i;
    }
    return chunks;
}
