#include "frequency_sort.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"

typedef struct {
    int value, count;
} Item;

static int by_count(const void *a, const void *b) {
    const Item *x = a, *y = b;
    return x->count != y->count ? x->count - y->count : y->value - x->value;
}

void frequency_sort(const int *nums, int n, int *out) {
    HashMap count = {0};
    Item *items = xmalloc((size_t)n * sizeof *items);
    for (int i = 0; i < n; i++) ++*map_at(&count, nums[i]);
    for (int i = 0; i < n; i++) items[i] = (Item){nums[i], (int)map_get(&count, nums[i], 0)};
    qsort(items, (size_t)n, sizeof *items, by_count);
    for (int i = 0; i < n; i++) out[i] = items[i].value;
    map_free(&count);
    free(items);
}
