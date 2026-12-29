#include "longest_repeating_replacement.h"

#include "util.h"

int character_replacement(const char *s, int k) {
    int best = 0;
    for (int start = 0; s[start]; start++) {
        int count[26] = {0}, most = 0;
        for (int end = start; s[end]; end++) {
            most = imax(most, ++count[s[end] - 'A']);
            int length = end - start + 1;
            if (length - most > k) break;
            best = imax(best, length);
        }
    }
    return best;
}
