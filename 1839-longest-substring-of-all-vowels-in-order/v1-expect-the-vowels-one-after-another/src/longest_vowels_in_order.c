#include "longest_vowels_in_order.h"

#include "util.h"

int longest_beautiful_substring(const char *word) {
    int best = 0;
    for (const char *at = word; *at;) {
        if (*at != 'a') {
            at++;
            continue;
        }
        const char *start = at, *vowel = "aeiou";
        for (; *vowel && *at == *vowel; vowel++) {
            while (*at == *vowel) at++;
        }
        if (!*vowel) best = imax(best, (int)(at - start));
    }
    return best;
}
