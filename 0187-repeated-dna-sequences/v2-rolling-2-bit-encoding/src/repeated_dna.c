#include "repeated_dna.h"

#include "hash_map.h"
#include "util.h"
#include "vec.h"

StrVec find_repeated_dna_sequences(const char *s) {
    static const int CODE[128] = {['A'] = 0, ['C'] = 1, ['G'] = 2, ['T'] = 3};
    HashMap seen = {0}, reported = {0};
    StrVec out = {0};
    int window = 0;
    for (int i = 0; s[i]; i++) {
        window = (window << 2 | CODE[(int)s[i]]) & ((1 << 20) - 1); /* the last 10 letters, 2 bits each */
        if (i >= 9 && !map_add(&seen, window) && map_add(&reported, window)) strvec_push(&out, copy_mem(s + i - 9, 10));
    }
    map_free(&seen);
    map_free(&reported);
    return out;
}
