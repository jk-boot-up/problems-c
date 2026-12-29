#include "count_binary_substrings.h"

#include "util.h"

int count_binary_substrings(const char *s) {
    int previous = 0, current = 1, total = 0; /* lengths of the last two runs */
    for (int i = 1; s[i]; i++) {
        if (s[i] == s[i - 1]) {
            current++;
            continue;
        }
        total += imin(previous, current);
        previous = current;
        current = 1;
    }
    return total + imin(previous, current);
}
