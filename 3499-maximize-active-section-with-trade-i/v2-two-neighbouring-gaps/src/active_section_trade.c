#include "active_section_trade.h"

#include "util.h"

int max_active_sections_after_trade(const char *s) {
    int ones = 0, before = 0, gain = 0; /* before: length of the last block of zeros */
    for (int i = 0, j = 0; s[i]; i = j) {
        while (s[j] == s[i]) j++;
        if (s[i] == '1') {
            ones += j - i;
            continue;
        }
        if (before > 0) gain = imax(gain, before + j - i);
        before = j - i;
    }
    return ones + gain;
}
