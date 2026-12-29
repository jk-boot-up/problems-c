#include "substring_beauty.h"

#include <limits.h>

#include "util.h"

int beauty_sum(const char *s) {
    int total = 0;
    for (int i = 0; s[i]; i++) {
        int count[26] = {0};
        for (int j = i; s[j]; j++) {
            count[s[j] - 'a']++;
            int most = 0, least = INT_MAX;
            for (int c = 0; c < 26; c++) {
                most = imax(most, count[c]);
                if (count[c] > 0) least = imin(least, count[c]);
            }
            total += most - least;
        }
    }
    return total;
}
