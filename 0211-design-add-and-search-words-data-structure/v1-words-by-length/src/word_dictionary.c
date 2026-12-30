#include "word_dictionary.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

#define MAX_LENGTH 25

struct WordDictionary {
    StrVec by_length[MAX_LENGTH + 1];
};

WordDictionary *word_dictionary_create(void) { return xcalloc(1, sizeof(WordDictionary)); }

void word_dictionary_add_word(WordDictionary *d, const char *word) {
    strvec_push(&d->by_length[strlen(word)], copy_str(word));
}

static bool matches(const char *pattern, const char *word) {
    for (; *word; pattern++, word++) {
        if (*pattern != '.' && *pattern != *word) return false;
    }
    return true;
}

bool word_dictionary_search(const WordDictionary *d, const char *word) {
    size_t length = strlen(word);
    if (length > MAX_LENGTH) return false;
    const StrVec *words = &d->by_length[length];
    for (int i = 0; i < words->len; i++) {
        if (matches(word, words->data[i])) return true;
    }
    return false;
}

void word_dictionary_free(WordDictionary *d) {
    for (int i = 0; i <= MAX_LENGTH; i++) strvec_free(&d->by_length[i]);
    free(d);
}
