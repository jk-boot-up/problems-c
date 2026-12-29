#include "find_all_anagrams.h"

#include <string.h>

#include "vec.h"

/* Applies delta to need[c] and returns how the number of non-zero entries changed. */
static int change(int *need, int c, int delta) {
    int before = need[c] != 0;
    need[c] += delta;
    return (need[c] != 0) - before;
}

Vec find_anagrams(const char *s, const char *p) {
    Vec out = {0};
    int k = (int)strlen(p), need[26] = {0}, diff = 0;
    for (int i = 0; i < k; i++) need[p[i] - 'a']++;
    for (int c = 0; c < 26; c++) diff += need[c] != 0;
    for (int i = 0; s[i]; i++) {
        diff += change(need, s[i] - 'a', -1);
        if (i >= k) diff += change(need, s[i - k] - 'a', +1);
        if (i >= k - 1 && diff == 0) vec_push(&out, i - k + 1);
    }
    return out;
}
