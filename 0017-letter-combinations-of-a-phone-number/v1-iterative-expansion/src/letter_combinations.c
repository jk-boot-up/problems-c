#include "letter_combinations.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

static const char *const KEYS[] = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

StrVec letter_combinations(const char *digits) {
    StrVec partial = {0};
    if (*digits == '\0') return partial;
    strvec_push(&partial, copy_str(""));
    for (int length = 0; digits[length]; length++) {
        StrVec next = {0};
        for (int i = 0; i < partial.len; i++) {
            for (const char *c = KEYS[digits[length] - '0']; *c; c++) {
                char *longer = xmalloc((size_t)length + 2);
                memcpy(longer, partial.data[i], (size_t)length);
                longer[length] = *c;
                longer[length + 1] = '\0';
                strvec_push(&next, longer);
            }
        }
        strvec_free(&partial);
        partial = next;
    }
    return partial;
}
