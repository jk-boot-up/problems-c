#include "group_anagrams.h"

#include <stdlib.h>

#include "hash_map.h"
#include "vec.h"

Vec2 group_anagrams(char *const *strs, int n) {
    Vec2 groups = {0};
    StrMap group_of = {0}; /* letter counts, as text -> index of the group */
    for (int i = 0; i < n; i++) {
        int count[26] = {0};
        for (const char *c = strs[i]; *c; c++) count[*c - 'a']++;
        StrBuf key = {0};
        for (int c = 0; c < 26; c++) {
            sb_int(&key, count[c]);
            sb_char(&key, ',');
        }
        if (!smap_has(&group_of, key.data)) {
            smap_put(&group_of, key.data, groups.len);
            vec2_push(&groups, (Vec){0});
        }
        vec_push(&groups.data[smap_get(&group_of, key.data, 0)], i);
        free(key.data);
    }
    smap_free(&group_of);
    return groups;
}
