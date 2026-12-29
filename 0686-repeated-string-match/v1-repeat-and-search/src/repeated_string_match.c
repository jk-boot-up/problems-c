#include "repeated_string_match.h"

#include <stdlib.h>
#include <string.h>

#include "vec.h"

int repeated_string_match(const char *a, const char *b) {
    int copies = (int)((strlen(b) + strlen(a) - 1) / strlen(a));
    StrBuf text = {0};
    for (int i = 0; i < copies; i++) sb_str(&text, a);
    int needed = -1;
    if (strstr(text.data, b)) {
        needed = copies;
    } else {
        sb_str(&text, a);
        if (strstr(text.data, b)) needed = copies + 1;
    }
    free(text.data);
    return needed;
}
