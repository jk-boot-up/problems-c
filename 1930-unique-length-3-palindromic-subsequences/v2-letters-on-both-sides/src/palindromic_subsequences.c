#include "palindromic_subsequences.h"

int count_palindromic_subsequence(const char *s) {
    int count[26] = {0}, outer[26] = {0}, total = 0; /* count: how often each letter is still to come */
    unsigned left = 0, right = 0;
    for (const char *c = s; *c; c++) {
        count[*c - 'a']++;
        right |= 1u << (*c - 'a');
    }
    for (; *s; s++) {
        int i = *s - 'a';
        if (--count[i] == 0) right &= ~(1u << i);
        outer[i] |= left & right;
        left |= 1u << i;
    }
    for (int i = 0; i < 26; i++) total += __builtin_popcount(outer[i]);
    return total;
}
