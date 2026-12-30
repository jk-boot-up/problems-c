#include "find_all_anagrams.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

Vec find_anagrams(const char *s, const char *p) {
    Vec out = {0};
    int n = (int)strlen(s), k = (int)strlen(p);
    char *wanted = copy_str(p), *part = xmalloc((size_t)k);
    qsort(wanted, (size_t)k, 1, cmp_char);
    for (int i = 0; i + k <= n; i++) {
        memcpy(part, s + i, (size_t)k);
        qsort(part, (size_t)k, 1, cmp_char);
        if (memcmp(part, wanted, (size_t)k) == 0) vec_push(&out, i);
    }
    free(wanted);
    free(part);
    return out;
}
