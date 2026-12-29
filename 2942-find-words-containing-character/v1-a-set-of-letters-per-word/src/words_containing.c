#include "words_containing.h"

#include "vec.h"

Vec find_words_containing(char *const *words, int n, char x) {
    Vec found = {0};
    for (int i = 0; i < n; i++) {
        int letters = 0;
        for (const char *c = words[i]; *c; c++) letters |= 1 << (*c - 'a');
        if (letters >> (x - 'a') & 1) vec_push(&found, i);
    }
    return found;
}
