#include "top_k_frequent.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "vec.h"

Vec top_k_frequent(const int *nums, int n, int k) {
    HashMap count = {0};
    for (int i = 0; i < n; i++) ++*map_at(&count, nums[i]);
    Vec *bucket = xcalloc((size_t)n + 1, sizeof *bucket); /* bucket[f] = the values that occur f times */
    for (MapEntry *e = map_next(&count, NULL); e; e = map_next(&count, e)) {
        vec_push(&bucket[e->value], (int)e->key);
    }
    Vec out = {0};
    for (int f = n; f > 0; f--) {
        for (int i = 0; i < bucket[f].len && out.len < k; i++) vec_push(&out, bucket[f].data[i]);
        vec_free(&bucket[f]);
    }
    free(bucket);
    map_free(&count);
    return out;
}
