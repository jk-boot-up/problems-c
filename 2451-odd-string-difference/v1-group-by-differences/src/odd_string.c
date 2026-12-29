#include "odd_string.h"

#include <stdlib.h>

#include "hash_map.h"
#include "vec.h"

const char *odd_string(char *const *words, int n) {
    StrMap count = {0}, last = {0}; /* by the differences: number of words and index of the last one */
    for (int i = 0; i < n; i++) {
        StrBuf differences = {0};
        for (const char *c = words[i]; c[1]; c++) {
            sb_int(&differences, c[1] - c[0]);
            sb_char(&differences, ',');
        }
        char *key = sb_take(&differences);
        ++*smap_at(&count, key);
        smap_put(&last, key, i);
        free(key);
    }
    const char *odd = NULL;
    for (MapEntry *e = NULL; (e = smap_next(&count, e));) {
        if (e->value == 1) odd = words[smap_get(&last, e->str, 0)];
    }
    smap_free(&count);
    smap_free(&last);
    return odd;
}
