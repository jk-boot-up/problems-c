#include "first_unique_character.h"

#include <string.h>

int first_uniq_char(const char *s) {
    for (int i = 0; s[i]; i++) {
        if (strchr(s, s[i]) == strrchr(s, s[i])) return i;
    }
    return -1;
}
