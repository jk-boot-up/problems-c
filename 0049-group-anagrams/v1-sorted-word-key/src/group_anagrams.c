#include "group_anagrams.h"

#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

Vec2 group_anagrams(char *const *strs, int n) {
    Vec2 groups = {0};
    StrMap group_of = {0}; /* sorted letters -> index of the group */
    for (int i = 0; i < n; i++) {
        char *key = copy_str(strs[i]);
        qsort(key, strlen(key), 1, cmp_char);
        if (!smap_has(&group_of, key)) {
            smap_put(&group_of, key, groups.len);
            vec2_push(&groups, (Vec){0});
        }
        vec_push(&groups.data[smap_get(&group_of, key, 0)], i);
        free(key);
    }
    smap_free(&group_of);
    return groups;
}
