#include "gcd_of_strings.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"
#include "vec.h"

static int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

static char *concat(const char *a, const char *b) {
    StrBuf both = {0};
    sb_str(&both, a);
    sb_str(&both, b);
    return sb_take(&both);
}

char *gcd_of_strings(const char *str1, const char *str2) {
    char *ab = concat(str1, str2), *ba = concat(str2, str1);
    bool same = strcmp(ab, ba) == 0;
    free(ab);
    free(ba);
    return same ? copy_mem(str1, gcd((int)strlen(str1), (int)strlen(str2))) : copy_str("");
}
