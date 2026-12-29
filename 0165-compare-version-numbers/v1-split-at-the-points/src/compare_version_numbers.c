#include "compare_version_numbers.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"
#include "vec.h"

static Vec split(const char *version) {
    Vec parts = {0};
    while (true) {
        char *end;
        vec_push(&parts, (int)strtol(version, &end, 10));
        if (!*end) return parts;
        version = end + 1; /* behind the point */
    }
}

int compare_version(const char *version1, const char *version2) {
    Vec a = split(version1), b = split(version2);
    int result = 0;
    for (int i = 0; i < imax(a.len, b.len) && result == 0; i++) {
        int x = i < a.len ? a.data[i] : 0, y = i < b.len ? b.data[i] : 0;
        result = cmp_int(&x, &y);
    }
    vec_free(&a);
    vec_free(&b);
    return result;
}
