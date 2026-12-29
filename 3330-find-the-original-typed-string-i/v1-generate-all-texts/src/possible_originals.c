#include "possible_originals.h"

#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "util.h"

int possible_string_count(const char *word) {
    StrMap texts = {0};
    smap_add(&texts, word);
    for (int from = 0; word[from]; from++) {
        if (from > 0 && word[from] == word[from - 1]) continue; /* not the start of a group */
        for (int to = from + 1; word[to] == word[from]; to++) {
            char *text = copy_str(word);
            strcpy(text + from, word + to);
            smap_add(&texts, text);
            free(text);
        }
    }
    int count = texts.map.size;
    smap_free(&texts);
    return count;
}
