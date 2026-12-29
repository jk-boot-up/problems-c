#include "substring_concatenation.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

Vec find_substring(const char *s, char *const *words, int k) {
    Vec out = {0};
    int len = (int)strlen(words[0]), n = (int)strlen(s);
    StrMap need = {0};
    for (int i = 0; i < k; i++) ++*smap_at(&need, words[i]);
    for (int i = 0; i + k * len <= n; i++) {
        StrMap seen = {0};
        int j = 0;
        for (; j < k; j++) {
            char *w = copy_mem(s + i + j * len, len);
            bool extra = ++*smap_at(&seen, w) > smap_get(&need, w, 0);
            free(w);
            if (extra) break;
        }
        if (j == k) vec_push(&out, i);
        smap_free(&seen);
    }
    smap_free(&need);
    return out;
}
