#include "count_vowel_substrings.h"

#include <string.h>

int count_vowel_substrings(const char *word) {
    static const char VOWELS[] = "aeiou";
    int total = 0;
    for (; *word; word++) {
        int mask = 0;
        for (const char *end = word; *end; end++) {
            const char *vowel = strchr(VOWELS, *end);
            if (!vowel) break;
            mask |= 1 << (vowel - VOWELS);
            if (mask == 31) total++;
        }
    }
    return total;
}
