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
    for (int length = 1; search_word[length - 1]; length++) {
        StrVec picks = {0};
        for (int i = 0; i < n && picks.len < 3; i++) {
            if (strncmp(sorted[i], search_word, (size_t)length) == 0) strvec_push(&picks, copy_str(sorted[i]));
        }
        out[length - 1] = picks;
    }
    free(sorted);
}
