#include "longest_substring_k_repeating.h"

#include <stdbool.h>
#include <string.h>

#include "util.h"

static int solve(const char *s, int lo, int hi, int k) {
    if (hi - lo < k) return 0;
    int count[26] = {0}, best = 0, start = lo;
    for (int i = lo; i < hi; i++) count[s[i] - 'a']++;
    bool split = false;
    for (int i = lo; i < hi; i++) {
        if (count[s[i] - 'a'] >= k) continue;
        split = true; /* no valid part contains this rare letter */
        best = imax(best, solve(s, start, i, k));
        start = i + 1;
    }
    return split ? imax(best, solve(s, start, hi, k)) : hi - lo;
}

int longest_substring(const char *s, int k) {
    return solve(s, 0, (int)strlen(s), k);
}
