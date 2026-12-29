#include "longest_repeating_replacement.h"

#include "util.h"

int character_replacement(const char *s, int k) {
    int count[26] = {0}, left = 0, max_count = 0, best = 0;
    for (int right = 0; s[right]; right++) {
        max_count = imax(max_count, ++count[s[right] - 'A']);
        if (right - left + 1 - max_count > k) count[s[left++] - 'A']--;
        best = imax(best, right - left + 1);
    }
    return best;
}
