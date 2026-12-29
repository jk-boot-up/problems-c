#include "frequency_difference.h"

#include <limits.h>

#include "util.h"

int max_difference(const char *s, int k) {
    int best = INT_MIN;
    for (int i = 0; s[i]; i++) {
        int count[5] = {0};
        for (int j = i; s[j]; j++) {
            count[s[j] - '0']++;
            if (j - i + 1 < k) continue;
            int odd = 0, even = INT_MAX;
            for (int c = 0; c < 5; c++) {
                if (count[c] % 2 == 1) odd = imax(odd, count[c]);
                else if (count[c] > 0) even = imin(even, count[c]);
            }
            if (odd > 0 && even < INT_MAX) best = imax(best, odd - even);
        }
    }
    return best;
}
