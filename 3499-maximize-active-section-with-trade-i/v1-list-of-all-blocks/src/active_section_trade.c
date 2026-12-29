#include "active_section_trade.h"

#include <string.h>

#include "util.h"
#include "vec.h"

int max_active_sections_after_trade(const char *s) {
    Vec gaps = {0}; /* lengths of the blocks of zeros */
    int zeros = 0, gain = 0;
    for (const char *c = s + strspn(s, "1"); *c; c += strspn(c, "1")) {
        int length = (int)strspn(c, "0");
        vec_push(&gaps, length);
        zeros += length;
        c += length;
    }
    for (int i = 1; i < gaps.len; i++) gain = imax(gain, gaps.data[i - 1] + gaps.data[i]);
    vec_free(&gaps);
    return (int)strlen(s) - zeros + gain;
}
