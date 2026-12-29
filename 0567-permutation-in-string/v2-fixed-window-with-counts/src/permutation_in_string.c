#include "permutation_in_string.h"

#include <stdbool.h>
#include <string.h>

/* Applies delta to need[c] and returns the change in the number of zero entries. */
static int update(int *need, int c, int delta) {
    int before = need[c] == 0;
    need[c] += delta;
    return (need[c] == 0) - before;
}

bool check_inclusion(const char *s1, const char *s2) {
    int k = (int)strlen(s1), need[26] = {0}, zero = 0;
    for (int i = 0; i < k; i++) need[s1[i] - 'a']++;
    for (int c = 0; c < 26; c++) zero += need[c] == 0;
    for (int i = 0; s2[i]; i++) {
        zero += update(need, s2[i] - 'a', -1);
        if (i >= k) zero += update(need, s2[i - k] - 'a', +1);
        if (zero == 26) return true;
    }
    return false;
}
