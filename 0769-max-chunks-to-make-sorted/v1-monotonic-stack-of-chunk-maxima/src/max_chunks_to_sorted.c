#include "max_chunks_to_sorted.h"

#include "util.h"
#include "vec.h"

int max_chunks_to_sorted(const int *arr, int n) {
    Vec maxima = {0}; /* a stack with the largest number of each part */
    for (int i = 0; i < n; i++) {
        int max = arr[i];
        while (maxima.len > 0 && vec_top(&maxima) > arr[i]) max = imax(max, vec_pop(&maxima));
        vec_push(&maxima, max);
    }
    int chunks = maxima.len;
    vec_free(&maxima);
    return chunks;
}
