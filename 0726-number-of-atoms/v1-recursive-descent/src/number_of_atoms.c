#include "number_of_atoms.h"

#include <ctype.h>
#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

static int read_number(const char **at) {
    int n = 0;
    while (isdigit((unsigned char)**at)) n = 10 * n + *(*at)++ - '0';
    return imax(1, n);
}

/* Returns the counts of all units up to the end or the next closing bracket; *at moves there. */
static StrMap parse(const char **at) {
    StrMap count = {0};
    while (**at && **at != ')') {
        if (**at == '(') {
            ++*at;
            StrMap inner = parse(at);
            ++*at; /* the closing bracket */
            int times = read_number(at);
            for (MapEntry *e = NULL; (e = smap_next(&inner, e));) *smap_at(&count, e->str) += e->value * times;
            smap_free(&inner);
        } else {
            const char *from = (*at)++;
            while (islower((unsigned char)**at)) ++*at;
            char *name = copy_mem(from, (int)(*at - from));
            *smap_at(&count, name) += read_number(at);
            free(name);
        }
    }
    return count;
}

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
    StrMap count = parse(&formula);
    char *result = write_counts(&count);
    smap_free(&count);
    return result;
}
