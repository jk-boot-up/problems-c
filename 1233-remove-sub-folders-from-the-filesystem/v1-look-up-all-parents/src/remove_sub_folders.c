#include "remove_sub_folders.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "util.h"
#include "vec.h"

StrVec remove_subfolders(char *const *folders, int n) {
    StrMap all = {0};
    StrVec out = {0};
    for (int i = 0; i < n; i++) smap_add(&all, folders[i]);
    for (int i = 0; i < n; i++) {
        char *path = copy_str(folders[i]), *slash;
        bool inside = false;
        while (!inside && (slash = strrchr(path, '/')) != path) {
            *slash = '\0'; /* now the path of the parent */
            inside = smap_has(&all, path);
        }
        if (!inside) strvec_push(&out, copy_str(folders[i]));
        free(path);
    }
    smap_free(&all);
    return out;
}
