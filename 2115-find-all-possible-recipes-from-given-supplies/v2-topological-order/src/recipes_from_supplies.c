#include "recipes_from_supplies.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

StrVec find_all_recipes(char *const *recipes, const StrVec *ingredients, int n, char *const *supplies, int count) {
    StrMap list_of = {0}; /* ingredient -> its list in used_by */
    Vec2 used_by = {0};
    int *missing = xmalloc((size_t)n * sizeof *missing);
    for (int i = 0; i < n; i++) {
        missing[i] = ingredients[i].len;
        for (int k = 0; k < ingredients[i].len; k++) {
            const char *name = ingredients[i].data[k];
            if (!smap_has(&list_of, name)) {
                smap_put(&list_of, name, used_by.len);
                vec2_push(&used_by, (Vec){0});
            }
            vec_push(&used_by.data[smap_get(&list_of, name, 0)], i);
        }
    }
    const char **ready = xmalloc((size_t)(count + n) * sizeof *ready);
    int tail = 0;
    for (int i = 0; i < count; i++) ready[tail++] = supplies[i];
    StrVec made = {0};
    for (int head = 0; head < tail; head++) {
        long long list = smap_get(&list_of, ready[head], -1);
        if (list < 0) continue; /* nobody needs it */
        for (int k = 0; k < used_by.data[list].len; k++) {
            int i = used_by.data[list].data[k];
            if (--missing[i] > 0) continue;
            strvec_push(&made, copy_str(recipes[i]));
            ready[tail++] = recipes[i];
        }
    }
    smap_free(&list_of);
    vec2_free(&used_by);
    free(missing);
    free(ready);
    return made;
}
