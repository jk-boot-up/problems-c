#include "unique_frequencies.h"

#include <limits.h>

#include "util.h"

int min_deletions(const char *s) {
    int count[26] = {0}, deletions = 0, limit = INT_MAX;
    for (; *s; s++) count[*s - 'a']++;
    sort_ints(count, 26);
    for (int i = 25; i >= 0; i--) {
        int keep = imin(count[i], limit);
        deletions += count[i] - keep;
        limit = imax(0, keep - 1);
    }
    return deletions;
}
