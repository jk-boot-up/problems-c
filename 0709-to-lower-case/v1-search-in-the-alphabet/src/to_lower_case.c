#include "to_lower_case.h"

#include <string.h>

#include "vec.h"

char *to_lower_case(const char *s) {
    const char *large = "ABCDEFGHIJKLMNOPQRSTUVWXYZ", *small = "abcdefghijklmnopqrstuvwxyz";
    StrBuf out = {0};
    for (; *s; s++) {
        const char *found = strchr(large, *s);
        sb_char(&out, found ? small[found - large] : *s);
    }
    return sb_take(&out);
}
