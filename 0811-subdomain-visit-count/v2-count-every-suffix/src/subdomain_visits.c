#include "subdomain_visits.h"

#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "vec.h"

StrVec subdomain_visits(char *const *cpdomains, int n) {
    StrMap visits = {0};
    for (int i = 0; i < n; i++) {
        const char *cut = strchr(cpdomains[i], ' ');
        for (; cut; cut = strchr(cut + 1, '.')) *smap_at(&visits, cut + 1) += atoi(cpdomains[i]);
    }
    StrVec out = {0};
    for (MapEntry *e = NULL; (e = smap_next(&visits, e));) {
        StrBuf entry = {0};
        sb_int(&entry, e->value);
        sb_char(&entry, ' ');
        sb_str(&entry, e->str);
        strvec_push(&out, sb_take(&entry));
    }
    smap_free(&visits);
    return out;
}
