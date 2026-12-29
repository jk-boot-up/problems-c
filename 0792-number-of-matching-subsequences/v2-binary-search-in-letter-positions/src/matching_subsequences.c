#include "matching_subsequences.h"

#include "vec.h"

/* Returns the first of the ascending places that is larger than last, or -1. */
static int next_place(const Vec *places, int last) {
    int lo = 0, hi = places->len;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (places->data[mid] > last) hi = mid; else lo = mid + 1;
    }
    return lo < places->len ? places->data[lo] : -1;
}

int num_matching_subseq(const char *s, char *const *words, int n) {
    Vec places[26] = {{0}}; /* the indices of each letter in s */
    int done = 0;
    for (int i = 0; s[i]; i++) vec_push(&places[s[i] - 'a'], i);
    for (int w = 0; w < n; w++) {
        const char *c = words[w];
        for (int last = -1; *c; c++) {
            last = next_place(&places[*c - 'a'], last);
            if (last < 0) break;
        }
        done += !*c;
    }
    for (int i = 0; i < 26; i++) vec_free(&places[i]);
    return done;
}
