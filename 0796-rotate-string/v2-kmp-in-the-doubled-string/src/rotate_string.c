#include "rotate_string.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool rotate_string(const char *s, const char *goal) {
    int n = (int)strlen(s);
    if (n != (int)strlen(goal)) return false;
    int *fail = xcalloc((size_t)n + 1, sizeof *fail); /* longest border of each beginning of goal */
    for (int i = 1, k = 0; i < n; i++) {
        while (k > 0 && goal[i] != goal[k]) k = fail[k - 1];
        if (goal[i] == goal[k]) k++;
        fail[i] = k;
    }
    bool found = false;
    for (int i = 0, k = 0; i < 2 * n && !found; i++) {
        while (k > 0 && s[i % n] != goal[k]) k = fail[k - 1];
        if (s[i % n] == goal[k]) k++;
        found = k == n;
    }
    free(fail);
    return found;
}
