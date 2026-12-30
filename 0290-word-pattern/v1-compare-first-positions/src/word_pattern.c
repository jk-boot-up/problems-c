#include "word_pattern.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

bool word_pattern(const char *pattern, const char *s) {
    char *copy = copy_str(s); /* strtok writes into its input */
    char **words = xmalloc((strlen(s) / 2 + 1) * sizeof *words);
    int n = 0;
    for (char *w = strtok(copy, " "); w; w = strtok(NULL, " ")) words[n++] = w;
    bool ok = n == (int)strlen(pattern);
    for (int i = 0; i < n && ok; i++) {
        int first = 0; /* where the word appears first */
        while (strcmp(words[first], words[i]) != 0) first++;
        ok = strchr(pattern, pattern[i]) - pattern == first;
    }
    free(words);
    free(copy);
    return ok;
}
