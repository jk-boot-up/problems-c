#include "permutation_in_string.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool check_inclusion(const char *s1, const char *s2) {
    int k = (int)strlen(s1), n = (int)strlen(s2);
    char *rest = xmalloc((size_t)k + 1); /* the letters of s1 not found yet */
    bool found = false;
    for (int start = 0; start + k <= n && !found; start++) {
        strcpy(rest, s1);
        for (int i = start; *rest; i++) {
            char *same = strchr(rest, s2[i]);
            if (!same) break;
            memmove(same, same + 1, strlen(same)); /* with the '\0' at the end */
        }
        found = *rest == '\0';
    }
    free(rest);
    return found;
}
