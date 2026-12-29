#include "max_length_two_occurrences.h"

#include "util.h"

int maximum_length_substring(const char *s) {
    int count[26] = {0}, best = 0;
    for (int from = 0, to = 0; s[to]; to++) {
        int c = s[to] - 'a';
        count[c]++;
        while (count[c] > 2) count[s[from++] - 'a']--;
        best = imax(best, to - from + 1);
    }
    return best;
}
