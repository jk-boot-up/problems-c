#include "least_unique_integers.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

int find_least_num_of_unique_ints(const int *arr, int n, int k) {
    HashMap count = {0};
    int *values = xcalloc((size_t)n + 1, sizeof *values); /* values[f]: how many values occur f times */
    for (int i = 0; i < n; i++) ++*map_at(&count, arr[i]);
    for (MapEntry *e = NULL; (e = map_next(&count, e));) values[e->value]++;
    int left = count.size;
    for (int f = 1; f <= k; f++) {
        int gone = imin(k / f, values[f]);
        left -= gone;
        k -= gone * f;
    }
    map_free(&count);
    free(values);
    return left;
}
