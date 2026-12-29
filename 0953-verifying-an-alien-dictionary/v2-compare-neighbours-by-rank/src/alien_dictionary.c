#include "alien_dictionary.h"

#include <stdbool.h>

bool is_alien_sorted(char *const *words, int n, const char *order) {
    int rank[26];
    for (int i = 0; i < 26; i++) rank[order[i] - 'a'] = i;
    for (int w = 1; w < n; w++) {
        const char *a = words[w - 1], *b = words[w];
        while (*a && *a == *b) a++, b++;
        if (!*a) continue;
        if (!*b || rank[*a - 'a'] > rank[*b - 'a']) return false;
    }
    return true;
}
