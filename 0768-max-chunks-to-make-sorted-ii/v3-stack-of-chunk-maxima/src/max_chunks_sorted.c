#include "max_chunks_sorted.h"

#include "util.h"
#include "vec.h"

int max_chunks_to_sorted(const int *arr, int n) {
    Vec maxima = {0}; /* of the chunks */
    for (int i = 0; i < n; i++) {
        int max = maxima.len == 0 ? arr[i] : imax(arr[i], vec_top(&maxima));
        while (maxima.len > 0 && vec_top(&maxima) > arr[i]) vec_pop(&maxima);
        vec_push(&maxima, max);
    }
    int chunks = maxima.len;
    vec_free(&maxima);
    return chunks;
}
