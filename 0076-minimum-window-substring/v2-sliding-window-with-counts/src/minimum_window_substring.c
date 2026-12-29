#include "minimum_window_substring.h"

#include <limits.h>
#include <string.h>

#include "util.h"

char *min_window(const char *s, const char *t) {
    int need[128] = {0};
    for (const char *c = t; *c; c++) need[(int)*c]++;
    int missing = (int)strlen(t), left = 0, best_start = 0, best_len = INT_MAX;
    for (int right = 0; s[right]; right++) {
        if (need[(int)s[right]]-- > 0) missing--;
        while (missing == 0) {
            if (right - left + 1 < best_len) {
                best_len = right - left + 1;
                best_start = left;
            }
            if (++need[(int)s[left++]] > 0) missing++;
        }
    }
    return best_len == INT_MAX ? copy_str("") : copy_mem(s + best_start, best_len);
}
