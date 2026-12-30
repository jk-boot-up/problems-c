#include "max_substring_occurrences.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

int max_freq(const char *s, int max_letters, int min_size, int max_size) {
    (void)max_size;
    StrMap seen = {0};
    char *text = xcalloc((size_t)min_size + 1, 1);
    int count[26] = {0}, different = 0, best = 0;
    for (int i = 0; s[i]; i++) {
        if (count[s[i] - 'a']++ == 0) different++;
        if (i >= min_size && --count[s[i - min_size] - 'a'] == 0) different--;
        if (i < min_size - 1 || different > max_letters) continue;
        memcpy(text, s + i - min_size + 1, (size_t)min_size);
        best = imax(best, (int)++*smap_at(&seen, text));
    }
    free(text);
    smap_free(&seen);
    return best;
}
