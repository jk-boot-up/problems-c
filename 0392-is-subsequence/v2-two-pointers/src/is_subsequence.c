#include "is_subsequence.h"

#include <stdbool.h>

bool is_subsequence(const char *s, const char *t) {
    for (; *t && *s; t++) {
        if (*s == *t) {
            s++;
        }
    }
    return *s == '\0';
}
