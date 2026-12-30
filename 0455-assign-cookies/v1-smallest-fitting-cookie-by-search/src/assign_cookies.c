#include "assign_cookies.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

int find_content_children(const int *g, int children, const int *s, int cookies) {
    bool *used = xcalloc((size_t)cookies + 1, sizeof *used);
    int content = 0;
    for (int i = 0; i < children; i++) {
        int best = -1;
        for (int j = 0; j < cookies; j++) {
            if (!used[j] && s[j] >= g[i] && (best < 0 || s[j] < s[best])) best = j;
        }
        if (best < 0) continue;
        used[best] = true;
        content++;
    }
    free(used);
    return content;
}
