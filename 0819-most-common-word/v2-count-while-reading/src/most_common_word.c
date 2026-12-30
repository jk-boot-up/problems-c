#include "most_common_word.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"

char *most_common_word(const char *paragraph, char *const *banned, int count) {
    StrMap skip = {0}, seen = {0};
    for (int i = 0; i < count; i++) smap_add(&skip, banned[i]);
    size_t size = strlen(paragraph) + 1;
    char *word = xmalloc(size), *best = xcalloc(size, 1);
    int length = 0;
    long long most = 0;
    for (size_t i = 0; i < size; i++) { /* the '\0' ends the last word */
        unsigned char c = (unsigned char)paragraph[i];
        if (isalpha(c)) {
            word[length++] = (char)tolower(c);
            continue;
        }
        word[length] = '\0';
        if (length > 0 && !smap_has(&skip, word) && ++*smap_at(&seen, word) > most) {
            most = smap_get(&seen, word, 0);
            strcpy(best, word);
        }
        length = 0;
    }
    smap_free(&skip);
    smap_free(&seen);
    free(word);
    return best;
}
