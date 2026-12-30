#include "relative_sort_array.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

typedef struct {
    int rank, value;
} Item;

static int by_rank_and_value(const void *a, const void *b) {
    const Item *x = a, *y = b;
    return x->rank != y->rank ? x->rank - y->rank : cmp_int(&x->value, &y->value);
}

void relative_sort_array(int *arr1, int n, const int *arr2, int k) {
    HashMap rank = {0}; /* value -> index in arr2 */
    for (int i = 0; i < k; i++) map_put(&rank, arr2[i], i);
    Item *items = xmalloc((size_t)n * sizeof *items);
    for (int i = 0; i < n; i++) items[i] = (Item){(int)map_get(&rank, arr1[i], k), arr1[i]};
    qsort(items, (size_t)n, sizeof *items, by_rank_and_value);
    for (int i = 0; i < n; i++) arr1[i] = items[i].value;
    map_free(&rank);
    free(items);
}
