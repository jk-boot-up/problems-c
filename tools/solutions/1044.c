//// h
/* Returns the longest part of s that occurs at least twice (also overlapping), or "". The caller frees it. */
char *longest_dup_substring(const char *s);
//// v1
char *longest_dup_substring(const char *s) {
    int n = (int)strlen(s), best = 0, start = 0;
    int *same = xcalloc((size_t)n + 1, sizeof *same); /* same[j]: equal letters from i and from j on */
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i + 1; j < n; j++) {
            same[j] = s[i] == s[j] ? same[j + 1] + 1 : 0;
            if (same[j] <= best) continue;
            best = same[j];
            start = i;
        }
    }
    free(same);
    return copy_mem(s + start, best);
}
//// v2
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
//// test
TEST(examples) {
    CHECK_STR_FREE("ana", longest_dup_substring("banana"));
    CHECK_STR_FREE("", longest_dup_substring("abcd"));
    CHECK_STR_FREE("aaaa", longest_dup_substring("aaaaa"));
    CHECK_STR_FREE("abc", longest_dup_substring("abcxabcy"));
}

TEST(only_one_letter) {
    char text[301];
    memset(text, 'a', 300);
    text[300] = '\0';
    CHECK_STR_FREE(text + 1, longest_dup_substring(text));
}
