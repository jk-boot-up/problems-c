#include "max_length_two_occurrences.h"

#include "util.h"

int maximum_length_substring(const char *s) {
    int best = 0;
    for (; *s; s++) {
        int count[26] = {0}, length = 0;
        while (s[length] && ++count[s[length] - 'a'] <= 2) length++;
        best = imax(best, length);
    }
    return best;
}
