#include "closest_equal_element.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

void solve_queries(const int *nums, int n, const int *queries, int q, int *out) {
    int *distance = xmalloc((size_t)n * sizeof *distance);
    for (int i = 0; i < n; i++) distance[i] = n;
    HashMap last = {0}; /* number -> its last position */
    for (int i = 0; i < 2 * n; i++) {
        const long long *found = map_find(&last, nums[i % n]);
        if (found) {
            int before = (int)*found;
            distance[i % n] = imin(distance[i % n], i - before);
            distance[before % n] = imin(distance[before % n], i - before);
        }
        map_put(&last, nums[i % n], i);
    }
    for (int k = 0; k < q; k++) out[k] = distance[queries[k]] == n ? -1 : distance[queries[k]];
    free(distance);
    map_free(&last);
}
