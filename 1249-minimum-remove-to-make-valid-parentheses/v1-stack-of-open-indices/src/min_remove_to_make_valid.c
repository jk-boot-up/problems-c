#include "min_remove_to_make_valid.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

char *min_remove_to_make_valid(const char *s) {
    int n = (int)strlen(s), size = 0, length = 0;
    bool *drop = calloc((size_t)n + 1, sizeof *drop);
    int *open = malloc((size_t)(n + 1) * sizeof *open); /* stack of the open brackets */
    for (int i = 0; i < n; i++) {
        if (s[i] == '(') open[size++] = i;
        else if (s[i] == ')' && size == 0) drop[i] = true;
        else if (s[i] == ')') size--;
    }
    while (size > 0) drop[open[--size]] = true;
    char *out = malloc((size_t)n + 1);
    for (int i = 0; i < n; i++) {
        if (!drop[i]) out[length++] = s[i];
    }
    out[length] = '\0';
    free(drop);
    free(open);
    return out;
}
