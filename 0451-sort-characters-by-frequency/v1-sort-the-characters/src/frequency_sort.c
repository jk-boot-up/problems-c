#include "frequency_sort.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

typedef struct {
    int count;
    char letter;
} Item;

static int by_count(const void *a, const void *b) {
    const Item *p = a, *q = b;
    return p->count != q->count ? cmp_int(&q->count, &p->count) : p->letter - q->letter;
}

char *frequency_sort(const char *s) {
    int count[128] = {0};
    size_t n = strlen(s);
    Item *items = xmalloc((n + 1) * sizeof *items);
    char *out = copy_str(s);
    for (size_t i = 0; i < n; i++) count[(int)s[i]]++;
    for (size_t i = 0; i < n; i++) items[i] = (Item){count[(int)s[i]], s[i]};
    qsort(items, n, sizeof *items, by_count);
    for (size_t i = 0; i < n; i++) out[i] = items[i].letter;
    free(items);
    return out;
}
