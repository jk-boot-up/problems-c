#include "distinct_subsequences.h"

#include <stdlib.h>

#include "hash_map.h"
#include "vec.h"

int distinct_subseq_ii(const char *s) {
    StrMap all = {0};
    smap_add(&all, "");
    for (; *s; s++) {
        StrVec longer = {0};
        for (MapEntry *e = NULL; (e = smap_next(&all, e));) {
            StrBuf text = {0};
            sb_str(&text, e->str);
            sb_char(&text, *s);
            strvec_push(&longer, sb_take(&text));
        }
        for (int i = 0; i < longer.len; i++) smap_add(&all, longer.data[i]);
        strvec_free(&longer);
    }
    int count = all.map.size - 1;
    smap_free(&all);
    return count % 1000000007;
}
