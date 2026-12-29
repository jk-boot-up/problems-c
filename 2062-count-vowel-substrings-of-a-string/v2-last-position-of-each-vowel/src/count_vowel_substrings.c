#include "count_vowel_substrings.h"

#include <string.h>

#include "util.h"

int count_vowel_substrings(const char *word) {
    static const char VOWELS[] = "aeiou";
    int last[] = {-1, -1, -1, -1, -1}, run_start = 0, total = 0;
    for (int i = 0; word[i]; i++) {
        const char *vowel = strchr(VOWELS, word[i]);
        if (!vowel) {
            run_start = i + 1;
            continue;
        }
        last[vowel - VOWELS] = i;
        int oldest = i;
        for (int v = 0; v < 5; v++) oldest = imin(oldest, last[v]);
        total += imax(0, oldest - run_start + 1);
    }
    return total;
}
