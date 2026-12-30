#include "valid_parenthesis_string.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool check_valid_string(const char *s) {
    size_t bytes = (strlen(s) + 2) * sizeof(bool);
    int n = (int)strlen(s);
    bool *possible = xmalloc(bytes), *next = xmalloc(bytes); /* possible[k]: k brackets can be open */
    memset(possible, 0, bytes);
    possible[0] = true;
    for (; *s; s++) {
        memset(next, 0, bytes);
        for (int open = 0; open <= n; open++) {
            if (!possible[open]) continue;
            if (*s != ')') next[open + 1] = true;
            if (*s != '(' && open > 0) next[open - 1] = true;
            if (*s == '*') next[open] = true;
        }
        memcpy(possible, next, bytes);
    }
    bool ok = possible[0];
    free(possible);
    free(next);
    return ok;
}
