#include "longest_substring.h"

#include "util.h"

int length_of_longest_substring(const char *s) {
    int last[128];
    for (int c = 0; c < 128; c++) last[c] = -1;
    int left = 0, best = 0;
    for (int right = 0; s[right]; right++) {
        int c = s[right];
        if (last[c] >= left) {
            left = last[c] + 1;
        }
        last[c] = right;
        best = imax(best, right - left + 1);
    }
    return best;
}
