#include "repeated_dna.h"

#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

StrVec find_repeated_dna_sequences(const char *s) {
    StrMap seen = {0}, reported = {0};
    StrVec out = {0};
    int n = (int)strlen(s);
    for (int i = 0; i + 10 <= n; i++) {
        char *part = copy_mem(s + i, 10);
        if (!smap_add(&seen, part) && smap_add(&reported, part)) strvec_push(&out, part);
        else free(part);
    }
    smap_free(&seen);
    smap_free(&reported);
    return out;
}
