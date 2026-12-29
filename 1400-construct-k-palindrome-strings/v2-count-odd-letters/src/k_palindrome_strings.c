#include "k_palindrome_strings.h"

#include <stdbool.h>

bool can_construct(const char *s, int k) {
    int odd = 0, n = 0; /* odd: a bit for each letter with an odd count */
    for (; s[n]; n++) odd ^= 1 << (s[n] - 'a');
    return __builtin_popcount(odd) <= k && k <= n;
}
