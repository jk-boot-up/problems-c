#include "valid_anagram.h"

#include <stdbool.h>

bool is_anagram(const char *s, const char *t) {
    int count[26] = {0};
    for (; *s; s++) count[*s - 'a']++;
    for (; *t; t++) count[*t - 'a']--;
    for (int c = 0; c < 26; c++) {
        if (count[c] != 0) return false;
    }
    return true;
}
