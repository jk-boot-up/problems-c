#include "happy_prefix.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

char *longest_prefix(const char *s) {
    const long long mod = 1000000007, base = 131;
    long long prefix = 0, suffix = 0, power = 1;
    size_t n = strlen(s), best = 0;
    for (size_t length = 1; length < n; length++) {
        prefix = (prefix * base + s[length - 1]) % mod;
        suffix = (suffix + s[n - length] * power) % mod;
        power = power * base % mod;
        if (prefix == suffix && memcmp(s, s + n - length, length) == 0) best = length;
    }
    return copy_mem(s, (int)best);
}
