#include "key_card_alert.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

static bool three_within_an_hour(Vec *times) {
    sort_ints(times->data, times->len);
    for (int i = 2; i < times->len; i++) {
        if (times->data[i] - times->data[i - 2] <= 60) return true;
    }
    return false;
}

StrVec alert_names(char *const *key_name, char *const *key_time, int n) {
    StrMap people = {0};                          /* name -> index in times */
    Vec *times = xcalloc((size_t)n, sizeof *times); /* minutes since midnight */
    for (int i = 0; i < n; i++) {
        int next = people.map.size, person = (int)smap_get(&people, key_name[i], next);
        if (person == next) smap_put(&people, key_name[i], person);
        vec_push(&times[person], 60 * atoi(key_time[i]) + atoi(key_time[i] + 3));
    }
    StrVec out = {0};
    for (MapEntry *e = NULL; (e = smap_next(&people, e));) {
        if (three_within_an_hour(&times[e->value])) strvec_push(&out, copy_str(e->str));
        vec_free(&times[e->value]);
    }
    if (out.len > 0) qsort(out.data, (size_t)out.len, sizeof *out.data, cmp_str);
    smap_free(&people);
    free(times);
    return out;
}
