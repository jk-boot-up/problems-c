#ifndef TRIE_H
#define TRIE_H

#include <stdbool.h>

/* A set of lowercase words that can be searched by prefix. Release it with trie_free. */
typedef struct Trie Trie;

Trie *trie_create(void);
void trie_insert(Trie *t, const char *word);
bool trie_search(const Trie *t, const char *word);
bool trie_starts_with(const Trie *t, const char *prefix);
void trie_free(Trie *t);

#endif
