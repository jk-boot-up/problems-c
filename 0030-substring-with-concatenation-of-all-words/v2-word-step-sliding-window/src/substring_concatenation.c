#include "substring_concatenation.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

Vec find_substring(const char *s, char *const *words, int k) {
    Vec out = {0};
    int len = (int)strlen(words[0]), n = (int)strlen(s);
    StrMap need = {0};
    for (int i = 0; i < k; i++) ++*smap_at(&need, words[i]);
    char *w = xmalloc((size_t)len + 1);
    w[len] = '\0';
    for (int offset = 0; offset < len; offset++) {
        StrMap have = {0};
        int left = offset, count = 0;
        for (int right = offset; right + len <= n; right += len) {
            memcpy(w, s + right, (size_t)len);
            long long wanted = smap_get(&need, w, 0);
            if (wanted == 0) { /* not one of the words: start again after it */
                smap_free(&have);
                count = 0;
                left = right + len;
                continue;
            }
            long long now = ++*smap_at(&have, w);
            count++;
            bool full = now <= wanted && count == k;
            if (full) vec_push(&out, left);
            while (now > wanted || full) { /* drop words from the left */
                full = false;
                char *first = copy_mem(s + left, len);
                --*smap_at(&have, first);
                if (strcmp(first, w) == 0) now--;
                free(first);
                left += len;
                count--;
            }
        }
        smap_free(&have);
    }
    free(w);
    smap_free(&need);
    sort_ints(out.data, out.len);
    return out;
}
