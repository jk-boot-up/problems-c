#include "longest_valid_parentheses.h"

#include <string.h>

#include "util.h"

static int scan(const char *s, int n, int from, int step) {
    int open = 0, close = 0, best = 0;
    for (int i = from; i >= 0 && i < n; i += step) {
        if (s[i] == '(') open++;
        else close++;
        if (open == close) best = imax(best, 2 * open);
        if (step * (close - open) > 0) open = close = 0;
    }
    return best;
}

int longest_valid_parentheses(const char *s) {
    int n = (int)strlen(s);
    return imax(scan(s, n, 0, 1), scan(s, n, n - 1, -1));
}
