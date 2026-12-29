#include "minimum_length_after_removal.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

int min_length(const char *s) {
    char *text = copy_str(s), *pair;
    while ((pair = strstr(text, "AB")) || (pair = strstr(text, "CD"))) memmove(pair, pair + 2, strlen(pair + 2) + 1);
    int length = (int)strlen(text);
    free(text);
    return length;
}
