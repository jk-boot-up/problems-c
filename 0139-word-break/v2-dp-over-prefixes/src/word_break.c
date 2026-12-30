#include "word_break.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

bool word_break(const char *s, char *const *word_dict, int n) {
    StrMap words = {0};
    int length = (int)strlen(s), max_len = 0;
    for (int i = 0; i < n; i++) {
        smap_add(&words, word_dict[i]);
        max_len = imax(max_len, (int)strlen(word_dict[i]));
    }
    bool *ok = xcalloc((size_t)length + 1, sizeof *ok);
    ok[0] = true;
    for (int i = 1; i <= length; i++) {
        for (int j = i - 1; j >= imax(0, i - max_len) && !ok[i]; j--) {
            if (!ok[j]) continue;
            char *part = copy_mem(s + j, i - j);
            ok[i] = smap_has(&words, part);
            free(part);
        }
    }
    bool result = ok[length];
    free(ok);
    smap_free(&words);
    return result;
}
