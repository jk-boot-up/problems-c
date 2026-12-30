#include "find_k_closest_elements.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

typedef struct {
    int distance, value;
} Item;

static int by_distance(const void *a, const void *b) {
    const Item *p = a, *q = b;
    if (p->distance != q->distance) return p->distance < q->distance ? -1 : 1;
    return cmp_int(&p->value, &q->value);
}

Vec find_closest_elements(const int *arr, int n, int k, int x) {
    Item *items = xmalloc((size_t)n * sizeof *items);
    for (int i = 0; i < n; i++) items[i] = (Item){abs(arr[i] - x), arr[i]};
    qsort(items, (size_t)n, sizeof *items, by_distance);
    Vec closest = {0};
    for (int i = 0; i < k; i++) vec_push(&closest, items[i].value);
    sort_ints(closest.data, closest.len);
    free(items);
    return closest;
}
