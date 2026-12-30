#include "number_of_atoms.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

/* Writes all names in order with their counts. */
static char *write_counts(StrMap *count) {
    const char **names = xmalloc(((size_t)count->map.size + 1) * sizeof *names);
    int size = 0;
    for (MapEntry *e = NULL; (e = smap_next(count, e));) names[size++] = e->str;
    qsort(names, (size_t)size, sizeof *names, cmp_str);
    StrBuf out = {0};
    for (int i = 0; i < size; i++) {
        long long atoms = smap_get(count, names[i], 0);
        sb_str(&out, names[i]);
        if (atoms > 1) sb_int(&out, atoms);
    }
    free(names);
    return sb_take(&out);
}

char *count_of_atoms(const char *formula) {
    StrMap count = {0};
    Vec multipliers = {0};
    vec_push(&multipliers, 1);
    int number = 0, place = 1, end = (int)strlen(formula); /* number: read so far; end: where the current name ends */
    for (int i = end - 1; i >= 0; i--) {
        unsigned char c = (unsigned char)formula[i];
        if (islower(c)) continue;
        if (isdigit(c)) {
            number += (c - '0') * place;
            if (i > 0 && isdigit((unsigned char)formula[i - 1])) place *= 10;
            end = i;
            continue;
        }
        int times = imax(1, number) * vec_top(&multipliers);
        if (c == ')') {
            vec_push(&multipliers, times);
        } else if (c == '(') {
            vec_pop(&multipliers);
        } else {
            char *name = copy_mem(formula + i, end - i);
            *smap_at(&count, name) += times;
            free(name);
        }
        number = 0;
        place = 1;
        end = i;
    }
    char *result = write_counts(&count);
    vec_free(&multipliers);
    smap_free(&count);
    return result;
}
