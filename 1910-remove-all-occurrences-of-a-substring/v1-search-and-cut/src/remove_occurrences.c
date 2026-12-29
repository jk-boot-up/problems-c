#include "remove_occurrences.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

char *remove_occurrences(const char *s, const char *part) {
    char *text = copy_str(s), *at;
    size_t length = strlen(part);
    while ((at = strstr(text, part)) != NULL) memmove(at, at + length, strlen(at + length) + 1);
    return text;
}
