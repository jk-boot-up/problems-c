#include "matching_subsequences.h"

int num_matching_subseq(const char *s, char *const *words, int n) {
    int done = 0;
    for (int w = 0; w < n; w++) {
        const char *at = words[w];
        for (const char *c = s; *c && *at; c++) at += *c == *at;
        done += !*at;
    }
    return done;
}
