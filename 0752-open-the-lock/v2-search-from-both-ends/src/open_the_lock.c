#include "open_the_lock.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "hash_map.h"

/* Stores the locks one turn away from near in next, except closed ones. Returns true if one of them is in far. */
static bool turn(const StrMap *near, const StrMap *far, StrMap *closed, StrMap *next) {
    for (MapEntry *e = smap_next(near, NULL); e; e = smap_next(near, e)) smap_add(closed, e->str);
    for (MapEntry *e = smap_next(near, NULL); e; e = smap_next(near, e)) {
        for (int w = 0; w < 4; w++) {
            for (int step = 1; step <= 9; step += 8) { /* 9 steps forward are one step back */
                char lock[5];
                strcpy(lock, e->str);
                lock[w] = (char)('0' + (lock[w] - '0' + step) % 10);
                if (smap_has(far, lock)) return true;
                if (!smap_has(closed, lock)) smap_add(next, lock);
            }
        }
    }
    return false;
}

int open_lock(char *const *deadends, int n, const char *target) {
    StrMap closed = {0}, near = {0}, far = {0};
    for (int i = 0; i < n; i++) smap_add(&closed, deadends[i]);
    int result = strcmp(target, "0000") == 0 ? 0 : -1;
    if (smap_has(&closed, "0000") || smap_has(&closed, target)) {
        result = -1;
    } else if (result < 0) {
        smap_add(&near, "0000");
        smap_add(&far, target);
    }
    for (int turns = 1; near.map.size > 0 && far.map.size > 0 && result < 0; turns++) {
        if (near.map.size > far.map.size) { /* go on from the smaller side */
            StrMap t = near;
            near = far;
            far = t;
        }
        StrMap next = {0};
        if (turn(&near, &far, &closed, &next)) result = turns;
        smap_free(&near);
        near = next;
    }
    smap_free(&closed);
    smap_free(&near);
    smap_free(&far);
    return result;
}
