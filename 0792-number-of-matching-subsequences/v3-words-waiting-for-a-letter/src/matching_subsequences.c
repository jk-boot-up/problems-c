#include "matching_subsequences.h"

#include <stdlib.h>

#include "alloc.h"

int num_matching_subseq(const char *s, char *const *words, int n) {
    int first[26], *next = xmalloc((size_t)n * sizeof *next), done = 0; /* linked lists of the words that wait for a letter */
    const char **at = xmalloc((size_t)n * sizeof *at);                  /* where each word waits */
    for (int i = 0; i < 26; i++) first[i] = -1;
    for (int w = 0; w < n; w++) {
        at[w] = words[w];
        next[w] = first[*at[w] - 'a'];
        first[*at[w] - 'a'] = w;
    }
    for (; *s; s++) {
        int w = first[*s - 'a'];
        first[*s - 'a'] = -1;
        for (int following; w >= 0; w = following) {
            following = next[w];
            if (!*++at[w]) {
                done++;
                continue;
            }
            next[w] = first[*at[w] - 'a'];
            first[*at[w] - 'a'] = w;
        }
    }
    free(next);
    free(at);
    return done;
}
