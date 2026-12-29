#include "combination_sum_ii.h"

#include <stdlib.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

/* Writes the values as text, so that a combination can be a key. The caller frees it. */
static char *key_of(const Vec *values) {
    StrBuf text = {0};
    for (int i = 0; i < values->len; i++) {
        sb_int(&text, values->data[i]);
        sb_char(&text, ',');
    }
    return sb_take(&text);
}

static void choose(const int *a, int n, int i, int left, Vec *chosen, StrMap *seen, Vec2 *out) {
    if (left == 0) {
        char *key = key_of(chosen);
        if (smap_add(seen, key)) vec2_push(out, vec_copy(chosen->data, chosen->len));
        free(key);
        return;
    }
    if (i == n || left < 0) return;
    vec_push(chosen, a[i]);
    choose(a, n, i + 1, left - a[i], chosen, seen, out);
    vec_pop(chosen);
    choose(a, n, i + 1, left, chosen, seen, out);
}

Vec2 combination_sum2(const int *candidates, int n, int target) {
    int *sorted = copy_ints(candidates, n);
    sort_ints(sorted, n);
    Vec2 out = {0};
    Vec chosen = {0};
    StrMap seen = {0};
    choose(sorted, n, 0, target, &chosen, &seen, &out);
    smap_free(&seen);
    vec_free(&chosen);
    free(sorted);
    return out;
}
