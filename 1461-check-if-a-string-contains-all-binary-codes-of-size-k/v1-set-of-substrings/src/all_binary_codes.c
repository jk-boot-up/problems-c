#include "all_binary_codes.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "util.h"

bool has_all_codes(const char *s, int k) {
    StrMap codes = {0};
    int n = (int)strlen(s);
    for (int i = 0; i + k <= n; i++) {
        char *code = copy_mem(s + i, k);
        smap_add(&codes, code);
        free(code);
    }
    bool all = codes.map.size == 1 << k;
    smap_free(&codes);
    return all;
}
