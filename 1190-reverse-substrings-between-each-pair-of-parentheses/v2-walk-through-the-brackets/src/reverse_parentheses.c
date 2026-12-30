#include "reverse_parentheses.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

char *reverse_parentheses(const char *s) {
    int n = (int)strlen(s), size = 0;
    int *partner = xmalloc(((size_t)n + 1) * sizeof *partner), *open = xmalloc(((size_t)n + 1) * sizeof *open), depth = 0;
    char *out = xmalloc((size_t)n + 1);
    for (int i = 0; i < n; i++) {
        if (s[i] == '(') open[depth++] = i;
        if (s[i] == ')') {
            partner[i] = open[--depth];
            partner[partner[i]] = i;
        }
    }
    for (int i = 0, step = 1; i < n; i += step) {
        if (s[i] == '(' || s[i] == ')') { /* jump to the other one and walk the other way */
            i = partner[i];
            step = -step;
        } else {
            out[size++] = s[i];
        }
    }
    out[size] = '\0';
    free(partner);
    free(open);
    return out;
}
