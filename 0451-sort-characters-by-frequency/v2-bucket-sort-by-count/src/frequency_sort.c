#include "frequency_sort.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

char *frequency_sort(const char *s) {
    int count[128] = {0}, n = (int)strlen(s);
    for (int i = 0; i < n; i++) count[(int)s[i]]++;
    Vec *buckets = xcalloc((size_t)n + 1, sizeof *buckets); /* buckets[f] = letters that occur f times */
    for (int c = 0; c < 128; c++) {
        if (count[c] > 0) vec_push(&buckets[count[c]], c);
    }
    StrBuf out = {0};
    for (int f = n; f > 0; f--) {
        for (int i = 0; i < buckets[f].len; i++) {
            for (int k = 0; k < f; k++) sb_char(&out, (char)buckets[f].data[i]);
        }
        vec_free(&buckets[f]);
    }
    free(buckets);
    return sb_take(&out);
}
