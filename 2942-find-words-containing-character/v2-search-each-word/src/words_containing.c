#include "words_containing.h"

#include <string.h>

#include "vec.h"

Vec find_words_containing(char *const *words, int n, char x) {
    Vec found = {0};
    for (int i = 0; i < n; i++) {
        if (strchr(words[i], x)) vec_push(&found, i);
    }
    return found;
}
