#include "letter_case_permutation.h"

#include <ctype.h>
#include <stdlib.h>

#include "util.h"
#include "vec.h"

static void build(char *text, int i, StrVec *out) {
    if (!text[i]) {
        strvec_push(out, copy_str(text));
        return;
    }
    build(text, i + 1, out);
    if (!isalpha((unsigned char)text[i])) return;
    text[i] ^= 32; /* the other case */
    build(text, i + 1, out);
    text[i] ^= 32;
}

StrVec letter_case_permutation(const char *s) {
    char *text = copy_str(s);
    StrVec out = {0};
    build(text, 0, &out);
    free(text);
    return out;
}
