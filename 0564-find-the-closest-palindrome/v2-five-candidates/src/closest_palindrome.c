#include "closest_palindrome.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

typedef unsigned long long Number; /* one candidate for 18 digits has 20 digits */

/* Returns the palindrome with so many digits that begins with the prefix. */
static Number mirror(Number prefix, int digits) {
    Number result = prefix;
    for (Number rest = digits % 2 == 0 ? prefix : prefix / 10; rest > 0; rest /= 10) result = 10 * result + rest % 10;
    return result;
}

static Number power_of_ten(int exponent) {
    Number p = 1;
    while (exponent-- > 0) p *= 10;
    return p;
}

char *nearest_palindromic(const char *n) {
    int d = (int)strlen(n);
    Number number = strtoull(n, NULL, 10), prefix = number / power_of_ten(d / 2), best = 0, distance = ULLONG_MAX;
    Number candidates[] = {power_of_ten(d - 1) - 1, power_of_ten(d) + 1, mirror(prefix - 1, d), mirror(prefix, d),
                           mirror(prefix + 1, d)};
    for (int i = 0; i < 5; i++) {
        Number c = candidates[i], now = c > number ? c - number : number - c;
        if (c == number || now > distance || (now == distance && c > best)) continue;
        best = c;
        distance = now;
    }
    char *out = xmalloc(24);
    snprintf(out, 24, "%llu", best);
    return out;
}
