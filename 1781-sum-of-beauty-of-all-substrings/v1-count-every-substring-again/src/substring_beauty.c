#include "substring_beauty.h"

#include <limits.h>

#include "util.h"

static int beauty(const char *s, int from, int to) {
    int count[26] = {0}, most = 0, least = INT_MAX;
    for (int i = from; i <= to; i++) count[s[i] - 'a']++;
    for (int c = 0; c < 26; c++) {
        most = imax(most, count[c]);
        if (count[c] > 0) least = imin(least, count[c]);
    }
    return most - least;
}

int beauty_sum(const char *s) {
    int total = 0;
    for (int i = 0; s[i]; i++) {
        for (int j = i; s[j]; j++) total += beauty(s, i, j);
    }
    return total;
}
