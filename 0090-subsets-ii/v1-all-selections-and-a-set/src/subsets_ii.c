#include "subsets_ii.h"

#include <stdlib.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

/* Order of a dictionary: compares value by value, and a row comes before its extensions. */
static int by_values(const void *a, const void *b) {
    const Vec *x = a, *y = b;
    for (int i = 0; i < x->len && i < y->len; i++) {
        if (x->data[i] != y->data[i]) return x->data[i] < y->data[i] ? -1 : 1;
    }
    return x->len - y->len;
}

Vec2 subsets_with_dup(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    StrMap seen = {0}; /* the subsets found, as text */
    Vec2 out = {0};
    for (int mask = 0; mask < 1 << n; mask++) {
        Vec subset = {0};
        StrBuf key = {0};
        for (int i = 0; i < n; i++) {
            if (!(mask >> i & 1)) continue;
            vec_push(&subset, a[i]);
            sb_int(&key, a[i]);
            sb_char(&key, ',');
        }
        char *text = sb_take(&key);
        if (smap_add(&seen, text)) vec2_push(&out, subset);
        else vec_free(&subset);
        free(text);
    }
    qsort(out.data, (size_t)out.len, sizeof *out.data, by_values);
    smap_free(&seen);
    free(a);
    return out;
}
