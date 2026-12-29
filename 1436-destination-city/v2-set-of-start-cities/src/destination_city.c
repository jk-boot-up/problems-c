#include "destination_city.h"

#include <stdlib.h>

#include "hash_map.h"

const char *dest_city(char *(*paths)[2], int n) {
    StrMap starts = {0};
    const char *last = NULL;
    for (int i = 0; i < n; i++) smap_add(&starts, paths[i][0]);
    for (int i = 0; i < n && !last; i++) {
        if (!smap_has(&starts, paths[i][1])) last = paths[i][1];
    }
    smap_free(&starts);
    return last;
}
