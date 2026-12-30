#include "trie.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

struct Trie {
    StrVec words; /* always sorted */
};

Trie *trie_create(void) { return xcalloc(1, sizeof(Trie)); }

/* Index of the first word that is not smaller than s. */
static int ceiling(const Trie *t, const char *s) {
    int lo = 0, hi = t->words.len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (strcmp(t->words.data[mid], s) < 0) lo = mid + 1; else hi = mid;
    }
    return lo;
}

bool trie_search(const Trie *t, const char *word) {
    int i = ceiling(t, word);
    return i < t->words.len && strcmp(t->words.data[i], word) == 0;
}

void trie_insert(Trie *t, const char *word) {
    if (trie_search(t, word)) return;
    int at = ceiling(t, word);
    strvec_push(&t->words, copy_str(word));
    char **data = t->words.data, *added = data[t->words.len - 1];
    memmove(data + at + 1, data + at, (size_t)(t->words.len - 1 - at) * sizeof *data);
    data[at] = added;
}

bool trie_starts_with(const Trie *t, const char *prefix) {
    int i = ceiling(t, prefix);
    return i < t->words.len && strncmp(t->words.data[i], prefix, strlen(prefix)) == 0;
}

void trie_free(Trie *t) {
    strvec_free(&t->words);
    free(t);
}
