#include "substrings_with_all_three.h"

#include <string.h>

int number_of_substrings(const char *s) {
    int n = (int)strlen(s), count = 0;
    for (int i = 0; i < n; i++) {
        int seen = 0; /* one bit per letter */
        for (int j = i; j < n; j++) {
            seen |= 1 << (s[j] - 'a');
            if (seen < 7) continue;
            count += n - j;
            break;
        }
    }
    return count;
}
