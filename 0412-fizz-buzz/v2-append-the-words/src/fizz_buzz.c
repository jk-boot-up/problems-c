#include "fizz_buzz.h"

#include <stdlib.h>

#include "vec.h"

static const struct {
    int divisor;
    const char *word;
} RULES[] = {{3, "Fizz"}, {5, "Buzz"}};

StrVec fizz_buzz(int n) {
    StrVec out = {0};
    for (int i = 1; i <= n; i++) {
        StrBuf text = {0};
        for (size_t k = 0; k < sizeof RULES / sizeof *RULES; k++) {
            if (i % RULES[k].divisor == 0) sb_str(&text, RULES[k].word);
        }
        if (text.len == 0) sb_int(&text, i);
        strvec_push(&out, sb_take(&text));
    }
    return out;
}
