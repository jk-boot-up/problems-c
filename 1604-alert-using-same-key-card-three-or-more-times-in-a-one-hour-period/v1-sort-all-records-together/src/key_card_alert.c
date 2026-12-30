#include "key_card_alert.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

typedef struct {
    const char *name, *time;
} Use;

static int by_name_and_time(const void *a, const void *b) {
    const Use *x = a, *y = b;
    int order = strcmp(x->name, y->name);
    return order != 0 ? order : strcmp(x->time, y->time);
}

static int minute(const char *time) { return 60 * atoi(time) + atoi(time + 3); }

StrVec alert_names(char *const *key_name, char *const *key_time, int n) {
    Use *uses = xmalloc((size_t)n * sizeof *uses);
    for (int i = 0; i < n; i++) uses[i] = (Use){key_name[i], key_time[i]};
    qsort(uses, (size_t)n, sizeof *uses, by_name_and_time);
    StrVec out = {0};
    for (int i = 2; i < n; i++) {
        const char *name = uses[i].name;
        if (strcmp(name, uses[i - 2].name) != 0 || minute(uses[i].time) - minute(uses[i - 2].time) > 60) continue;
        if (out.len == 0 || strcmp(out.data[out.len - 1], name) != 0) strvec_push(&out, copy_str(name));
    }
    free(uses);
    return out;
}
