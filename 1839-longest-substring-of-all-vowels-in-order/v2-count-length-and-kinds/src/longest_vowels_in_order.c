#include "longest_vowels_in_order.h"

#include "util.h"

int longest_beautiful_substring(const char *word) {
    int best = 0, length = 1, kinds = 1;
    for (int i = 1; word[0] && word[i]; i++) {
        if (word[i] < word[i - 1]) length = kinds = 0;
        length++;
        if (word[i] != word[i - 1]) kinds++;
        if (kinds == 5) best = imax(best, length);
    }
    return best;
}
