#include "gcd_of_strings.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"
#include "vec.h"

/* Returns whether repeating the first `length` characters of part gives text. */
static bool divides(const char *part, int length, const char *text) {
    int n = (int)strlen(text);
    if (n % length != 0) return false;
    StrBuf repeated = {0};
    while (repeated.len < n) sb_mem(&repeated, part, length);
    bool same = strcmp(repeated.data, text) == 0;
    free(repeated.data);
    return same;
}

char *gcd_of_strings(const char *str1, const char *str2) {
    for (int length = imin((int)strlen(str1), (int)strlen(str2)); length > 0; length--) {
        if (divides(str1, length, str1) && divides(str1, length, str2)) return copy_mem(str1, length);
    }
    return copy_str("");
}
