#include "count_and_say.h"

#include <stdlib.h>

#include "util.h"
#include "vec.h"

char *count_and_say(int n) {
    char *term = copy_str("1");
    for (int k = 1; k < n; k++) {
        StrBuf next = {0};
        for (int i = 0, j = 0; term[i]; i = j) {
            while (term[j] == term[i]) j++;
            sb_int(&next, j - i);
            sb_char(&next, term[i]);
        }
        free(term);
        term = sb_take(&next);
    }
    return term;
}
