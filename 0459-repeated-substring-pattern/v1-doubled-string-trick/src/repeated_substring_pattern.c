#include "repeated_substring_pattern.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool repeated_substring_pattern(const char *s) {
    size_t n = strlen(s);
    char *doubled = xmalloc(2 * n + 1);
    memcpy(doubled, s, n);
    memcpy(doubled + n, s, n);
    doubled[2 * n - 1] = '\0'; /* without the last letter; the first one is skipped below */
    bool found = strstr(doubled + 1, s) != NULL;
    free(doubled);
    return found;
}
