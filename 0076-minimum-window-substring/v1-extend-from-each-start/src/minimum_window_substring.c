#include "minimum_window_substring.h"

#include <limits.h>
#include <string.h>

#include "util.h"

char *min_window(const char *s, const char *t) {
    int best_start = 0, best_len = INT_MAX;
    for (int start = 0; s[start]; start++) {
        int need[128] = {0};
        for (const char *c = t; *c; c++) need[(int)*c]++;
        int missing = (int)strlen(t);
        for (int end = start; s[end]; end++) {
            if (need[(int)s[end]]-- > 0) missing--;
            if (missing > 0) continue;
            if (end - start + 1 < best_len) {
                best_len = end - start + 1;
                best_start = start;
            }
            break;
        }
    }
    return best_len == INT_MAX ? copy_str("") : copy_mem(s + best_start, best_len);
}
