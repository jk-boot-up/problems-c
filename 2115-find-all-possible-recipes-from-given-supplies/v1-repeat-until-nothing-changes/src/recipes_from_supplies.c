#include "recipes_from_supplies.h"

#include <stdbool.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

StrVec find_all_recipes(char *const *recipes, const StrVec *ingredients, int n, char *const *supplies, int count) {
    StrMap have = {0};
    StrVec made = {0};
    for (int i = 0; i < count; i++) smap_add(&have, supplies[i]);
    for (bool changed = true; changed;) {
        changed = false;
        for (int i = 0; i < n; i++) {
            if (smap_has(&have, recipes[i])) continue;
            bool all = true;
            for (int k = 0; k < ingredients[i].len; k++) all &= smap_has(&have, ingredients[i].data[k]);
            if (!all) continue;
            smap_add(&have, recipes[i]);
            strvec_push(&made, copy_str(recipes[i]));
            changed = true;
        }
    }
    smap_free(&have);
    return made;
}
