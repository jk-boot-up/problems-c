#include "count_binary_substrings.h"

int count_binary_substrings(const char *s) {
    int total = 0;
    for (int i = 1; s[0] && s[i]; i++) {
        char left = s[i - 1], right = s[i];
        if (left == right) continue;
        for (int a = i - 1, b = i; a >= 0 && s[a] == left && s[b] == right; a--, b++) total++;
    }
    return total;
}
