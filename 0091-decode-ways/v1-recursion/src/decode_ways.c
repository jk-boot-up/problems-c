#include "decode_ways.h"

int num_decodings(const char *s) {
    if (*s == '\0') return 1;
    if (*s == '0') return 0;
    int ways = num_decodings(s + 1);
    if (s[1] && (s[0] - '0') * 10 + (s[1] - '0') <= 26) ways += num_decodings(s + 2);
    return ways;
}
