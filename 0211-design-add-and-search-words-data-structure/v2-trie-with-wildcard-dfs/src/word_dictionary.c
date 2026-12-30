#include "word_dictionary.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

struct WordDictionary { /* a node of the trie; the root is the dictionary itself */
    WordDictionary *children[26];
    bool end;
};

WordDictionary *word_dictionary_create(void) { return xcalloc(1, sizeof(WordDictionary)); }

void word_dictionary_add_word(WordDictionary *d, const char *word) {
    for (; *word; word++) {
        WordDictionary **child = &d->children[*word - 'a'];
        if (!*child) *child = word_dictionary_create();
        d = *child;
    }
    d->end = true;
}

bool word_dictionary_search(const WordDictionary *d, const char *word) {
    if (!d) return false;
    if (*word == '\0') return d->end;
    if (*word != '.') return word_dictionary_search(d->children[*word - 'a'], word + 1);
    for (int i = 0; i < 26; i++) {
        if (word_dictionary_search(d->children[i], word + 1)) return true;
    }
    return false;
}

void word_dictionary_free(WordDictionary *d) {
    if (!d) return;
    for (int i = 0; i < 26; i++) word_dictionary_free(d->children[i]);
    free(d);
}
