#include "longest_duplicate_substring.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

#define MOD ((1LL << 61) - 1)
#define BASE 911

__extension__ typedef unsigned __int128 Wide;

static long long times(long long a, long long b) { return (long long)((Wide)a * (Wide)b % (Wide)MOD); }

/* Returns a start from which the next length letters also occur earlier, or -1. */
static int duplicate(const char *s, int n, int length) {
    HashMap last_start = {0};                             /* hash value -> last start with it */
    int *previous = xmalloc((size_t)n * sizeof *previous); /* the start with the same hash value before, or -1 */
    long long hash = 0, power = 1;
    int result = -1;
    for (int i = 0; i < length; i++) power = times(power, BASE);
    for (int i = 0; i < n && result < 0; i++) {
        hash = (times(hash, BASE) + s[i]) % MOD;
        if (i >= length) hash = (hash - times(power, s[i - length]) + MOD) % MOD;
        if (i < length - 1) continue;
        int from = i - length + 1;
        previous[from] = (int)map_get(&last_start, hash, -1);
        for (int other = previous[from]; other >= 0 && result < 0; other = previous[other]) {
            if (memcmp(s + from, s + other, (size_t)length) == 0) result = from;
        }
        map_put(&last_start, hash, from);
    }
    map_free(&last_start);
    free(previous);
    return result;
}

char *longest_dup_substring(const char *s) {
    int n = (int)strlen(s), lo = 0, hi = n - 1, start = 0;
    while (lo < hi) {
        int length = lo + (hi - lo + 1) / 2, at = duplicate(s, n, length);
        if (at < 0) {
            hi = length - 1;
        } else {
            lo = length;
            start = at;
        }
    }
    return copy_mem(s + start, lo);
}
