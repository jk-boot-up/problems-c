#include "decode_ways.h"

int num_decodings(const char *s) {
    int prev2 = 1, prev1 = s[0] == '0' ? 0 : 1;
    for (int i = 1; s[i]; i++) {
        int cur = 0;
        if (s[i] != '0') cur += prev1;
        int two = (s[i - 1] - '0') * 10 + (s[i] - '0');
        if (two >= 10 && two <= 26) cur += prev2;
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}
