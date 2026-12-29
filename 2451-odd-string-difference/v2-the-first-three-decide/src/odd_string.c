#include "odd_string.h"

#include <stdbool.h>

static bool same(const char *a, const char *b) {
    int shift = a[0] - b[0];
    for (; *a; a++, b++) {
        if (*a - *b != shift) return false;
    }
    return true;
}

const char *odd_string(char *const *words, int n) {
    if (!same(words[0], words[1])) return same(words[0], words[2]) ? words[1] : words[0];
    int i = 2;
    while (i < n - 1 && same(words[0], words[i])) i++;
    return words[i];
}
