#include "shortest_beautiful_substring.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

char *shortest_beautiful_substring(const char *s, int k) {
    const char *best = "";
    int size = INT_MAX;
    for (int l = 0, r = 0, ones = 0; s[r]; r++) {
        ones += s[r] - '0';
        while (ones > k || (l < r && s[l] == '0')) ones -= s[l++] - '0';
        int length = r - l + 1;
        if (ones < k || length > size) continue;
        if (length == size && strncmp(s + l, best, (size_t)length) >= 0) continue;
        best = s + l;
        size = length;
    }
    return size == INT_MAX ? copy_str("") : copy_mem(best, size);
}
