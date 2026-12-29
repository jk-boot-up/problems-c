#include "least_unique_integers.h"

#include <stdlib.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

int find_least_num_of_unique_ints(const int *arr, int n, int k) {
    HashMap count = {0};
    Vec counts = {0};
    for (int i = 0; i < n; i++) ++*map_at(&count, arr[i]);
    for (MapEntry *e = NULL; (e = map_next(&count, e));) vec_push(&counts, (int)e->value);
    sort_ints(counts.data, counts.len);
    int gone = 0;
    while (gone < counts.len && counts.data[gone] <= k) k -= counts.data[gone++];
    int left = counts.len - gone;
    map_free(&count);
    vec_free(&counts);
    return left;
}
