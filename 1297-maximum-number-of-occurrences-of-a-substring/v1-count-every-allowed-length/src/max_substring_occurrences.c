#include "max_substring_occurrences.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

int max_freq(const char *s, int max_letters, int min_size, int max_size) {
    StrMap seen = {0};
    char *text = xmalloc((size_t)max_size + 1);
    int best = 0;
    for (; *s; s++) {
        int letters = 0; /* one bit per letter */
        for (int j = 0; j < max_size && s[j]; j++) {
            letters |= 1 << (s[j] - 'a');
            if (__builtin_popcount((unsigned)letters) > max_letters) break;
            text[j] = s[j];
            text[j + 1] = '\0';
            if (j + 1 >= min_size) best = imax(best, (int)++*smap_at(&seen, text));
        }
    }
    free(text);
    smap_free(&seen);
    return best;
}
