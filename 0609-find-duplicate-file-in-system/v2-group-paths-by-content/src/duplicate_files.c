#include "duplicate_files.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"
#include "vec.h"

typedef struct {
    StrBuf paths;
    int files;
} Group;

StrVec find_duplicate(char *const *lines, int n) {
    StrMap by_content = {0}; /* content -> pointer to its group */
    for (int i = 0; i < n; i++) {
        int directory = (int)strcspn(lines[i], " ");
        for (const char *at = lines[i] + directory; *at == ' ';) {
            const char *name = at + 1, *open = strchr(name, '('), *close = strchr(open, ')');
            char *content = copy_mem(open + 1, (int)(close - open - 1));
            long long *entry = smap_at(&by_content, content);
            if (!*entry) *entry = (intptr_t)xcalloc(1, sizeof(Group));
            Group *group = (Group *)(intptr_t)*entry;
            if (group->files++ > 0) sb_char(&group->paths, ' ');
            sb_mem(&group->paths, lines[i], directory);
            sb_char(&group->paths, '/');
            sb_mem(&group->paths, name, (int)(open - name));
            free(content);
            at = close + 1;
        }
    }
    StrVec groups = {0};
    for (MapEntry *e = NULL; (e = smap_next(&by_content, e));) {
        Group *group = (Group *)(intptr_t)e->value;
        if (group->files > 1) strvec_push(&groups, sb_take(&group->paths));
        else free(group->paths.data);
        free(group);
    }
    smap_free(&by_content);
    return groups;
}
