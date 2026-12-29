#include "buddy_strings.h"

#include <stdbool.h>
#include <string.h>

bool buddy_strings(const char *s, const char *goal) {
    if (strlen(s) != strlen(goal)) return false;
    int first = -1, different = 0, seen = 0;
    bool twice = false; /* whether some letter occurs twice */
    for (int i = 0; s[i]; i++) {
        int bit = 1 << (s[i] - 'a');
        twice |= (seen & bit) != 0;
        seen |= bit;
        if (s[i] == goal[i]) continue;
        if (++different == 1) first = i;
        else if (different > 2 || s[i] != goal[first] || s[first] != goal[i]) return false;
    }
    return different == 2 || (different == 0 && twice);
}
