#include "shortest_beautiful_substring.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

char *shortest_beautiful_substring(const char *s, int k) {
    int n = (int)strlen(s);
    for (int length = k; length <= n; length++) {
        const char *best = NULL;
        for (int i = 0; i + length <= n; i++) {
            int ones = 0;
            for (int j = i; j < i + length; j++) ones += s[j] == '1';
            if (ones == k && (!best || strncmp(s + i, best, (size_t)length) < 0)) best = s + i;
        }
        if (best) return copy_mem(best, length);
    }
    return copy_str("");
}
