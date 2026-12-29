#include "alien_dictionary.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

/* Replaces each letter by the normal letter with the same rank. The caller frees the result. */
static char *translate(const char *word, const char *order) {
    char *result = copy_str(word);
    for (char *c = result; *c; c++) *c = (char)('a' + (strchr(order, *c) - order));
    return result;
}

bool is_alien_sorted(char *const *words, int n, const char *order) {
    char *last = copy_str("");
    bool sorted = true;
    for (int i = 0; i < n && sorted; i++) {
        char *now = translate(words[i], order);
        sorted = strcmp(last, now) <= 0;
        free(last);
        last = now;
    }
    free(last);
    return sorted;
}
