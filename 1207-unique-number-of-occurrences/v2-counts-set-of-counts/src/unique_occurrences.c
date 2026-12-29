#include "unique_occurrences.h"

#include <stdbool.h>
#include <stdlib.h>

#include "hash_map.h"

bool unique_occurrences(const int *arr, int n) {
    HashMap count = {0}, seen = {0};
    for (int i = 0; i < n; i++) ++*map_at(&count, arr[i]);
    bool unique = true;
    for (MapEntry *e = map_next(&count, NULL); e && unique; e = map_next(&count, e)) {
        unique = map_add(&seen, e->value);
    }
    map_free(&count);
    map_free(&seen);
    return unique;
}
