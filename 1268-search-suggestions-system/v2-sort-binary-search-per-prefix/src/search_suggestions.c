#include "search_suggestions.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

void suggested_products(char *const *products, int n, const char *search_word, StrVec *out) {
    char **sorted = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, products, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_str);
    for (size_t length = 1; search_word[length - 1]; length++) {
        int lo = 0, hi = n; /* find the first product that is not smaller than the prefix */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (strncmp(sorted[mid], search_word, length) < 0) lo = mid + 1; else hi = mid;
        }
        StrVec picks = {0};
        for (int i = lo; i < imin(lo + 3, n) && strncmp(sorted[i], search_word, length) == 0; i++) {
            strvec_push(&picks, copy_str(sorted[i]));
        }
        out[length - 1] = picks;
    }
    free(sorted);
}
