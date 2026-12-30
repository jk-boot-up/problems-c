#include "trie.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

struct Trie { /* a node; the root is the trie itself */
    Trie *children[26];
    bool end;
};

Trie *trie_create(void) { return xcalloc(1, sizeof(Trie)); }

void trie_insert(Trie *t, const char *word) {
    for (; *word; word++) {
        Trie **child = &t->children[*word - 'a'];
        if (!*child) *child = trie_create();
        t = *child;
    }
    t->end = true;
}

static const Trie *walk(const Trie *t, const char *s) {
    for (; *s && t; s++) t = t->children[*s - 'a'];
    return t;
}

bool trie_search(const Trie *t, const char *word) {
    const Trie *n = walk(t, word);
    return n && n->end;
}

bool trie_starts_with(const Trie *t, const char *prefix) { return walk(t, prefix) != NULL; }

void trie_free(Trie *t) {
    if (!t) return;
    for (int i = 0; i < 26; i++) trie_free(t->children[i]);
    free(t);
}
