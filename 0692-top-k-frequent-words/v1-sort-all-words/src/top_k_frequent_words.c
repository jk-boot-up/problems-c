#include "top_k_frequent_words.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

static int by_count(const void *a, const void *b) {
    const MapEntry *p = *(MapEntry *const *)a, *q = *(MapEntry *const *)b;
    if (p->value != q->value) return p->value > q->value ? -1 : 1;
    return strcmp(p->str, q->str);
}

StrVec top_k_frequent(char *const *words, int n, int k) {
    StrMap count = {0};
    for (int i = 0; i < n; i++) ++*smap_at(&count, words[i]);
    MapEntry **unique = xmalloc((size_t)count.map.size * sizeof *unique);
    int size = 0;
    for (MapEntry *e = smap_next(&count, NULL); e; e = smap_next(&count, e)) unique[size++] = e;
    qsort(unique, (size_t)size, sizeof *unique, by_count);
    StrVec out = {0};
    for (int i = 0; i < k; i++) strvec_push(&out, copy_str(unique[i]->str));
    free(unique);
    smap_free(&count);
    return out;
}
