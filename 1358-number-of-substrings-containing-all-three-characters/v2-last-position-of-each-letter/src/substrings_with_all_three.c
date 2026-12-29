#include "substrings_with_all_three.h"

#include "util.h"

int number_of_substrings(const char *s) {
    int last[] = {-1, -1, -1}, count = 0;
    for (int i = 0; s[i]; i++) {
        last[s[i] - 'a'] = i;
        count += 1 + imin(last[0], imin(last[1], last[2]));
    }
    return count;
}
