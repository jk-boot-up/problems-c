#include "letter_combinations.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

static const char *const KEYS[] = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};

static void backtrack(const char *digits, int i, char *text, StrVec *out) {
    if (digits[i] == '\0') {
        strvec_push(out, copy_mem(text, i));
        return;
    }
    for (const char *c = KEYS[digits[i] - '0']; *c; c++) {
        text[i] = *c; /* overwrites the previous choice, so there is nothing to undo */
        backtrack(digits, i + 1, text, out);
    }
}

StrVec letter_combinations(const char *digits) {
    StrVec out = {0};
    char *text = xmalloc(strlen(digits) + 1);
    if (*digits) backtrack(digits, 0, text, &out);
    free(text);
    return out;
}
