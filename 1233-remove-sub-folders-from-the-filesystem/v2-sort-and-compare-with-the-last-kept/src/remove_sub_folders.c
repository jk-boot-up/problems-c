#include "remove_sub_folders.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

StrVec remove_subfolders(char *const *folders, int n) {
    char **sorted = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, folders, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_str);
    StrVec out = {0};
    size_t length = 0; /* of the last folder in out */
    for (int i = 0; i < n; i++) {
        bool inside = i > 0 && strncmp(sorted[i], out.data[out.len - 1], length) == 0 && sorted[i][length] == '/';
        if (inside) continue;
        strvec_push(&out, copy_str(sorted[i]));
        length = strlen(sorted[i]);
    }
    free(sorted);
    return out;
}
