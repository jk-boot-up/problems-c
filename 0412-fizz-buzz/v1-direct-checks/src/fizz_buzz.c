#include "fizz_buzz.h"

#include <stdio.h>

#include "util.h"
#include "vec.h"

StrVec fizz_buzz(int n) {
    StrVec out = {0};
    for (int i = 1; i <= n; i++) {
        char text[16];
        if (i % 3 == 0 || i % 5 == 0) snprintf(text, sizeof text, "%s%s", i % 3 == 0 ? "Fizz" : "", i % 5 == 0 ? "Buzz" : "");
        else snprintf(text, sizeof text, "%d", i);
        strvec_push(&out, copy_str(text));
    }
    return out;
}
