#include "rank_transform.h"

#include <stdlib.h>

#include "hash_map.h"
#include "util.h"

void array_rank_transform(const int *arr, int n, int *out) {
    int *sorted = copy_ints(arr, n);
    HashMap rank = {0};
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) {
        if (!map_has(&rank, sorted[i])) map_put(&rank, sorted[i], rank.size + 1);
    }
    for (int i = 0; i < n; i++) out[i] = (int)map_get(&rank, arr[i], 0);
    free(sorted);
    map_free(&rank);
}
