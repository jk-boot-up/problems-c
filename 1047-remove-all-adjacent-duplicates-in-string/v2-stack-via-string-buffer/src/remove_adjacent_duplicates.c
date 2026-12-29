#include "remove_adjacent_duplicates.h"

#include "vec.h"

char *remove_duplicates(const char *s) {
    StrBuf out = {0};
    for (; *s; s++) {
        if (out.len > 0 && out.data[out.len - 1] == *s) out.len--;
        else sb_char(&out, *s);
    }
    return sb_take(&out);
}
