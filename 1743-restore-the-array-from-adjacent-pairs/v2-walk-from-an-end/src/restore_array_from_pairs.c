#include "restore_array_from_pairs.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"

typedef struct {
    int near[2], size; /* the neighbours of a number */
} Neighbours;

static Neighbours *neighbours_of(int number, HashMap *index_of, Neighbours *all) {
    if (!map_has(index_of, number)) map_put(index_of, number, index_of->size);
    return &all[map_get(index_of, number, 0)];
}

void restore_array(int (*pairs)[2], int count, int *out) {
    HashMap index_of = {0}; /* number -> index in all */
    Neighbours *all = xcalloc((size_t)count + 1, sizeof *all);
    for (int i = 0; i < count; i++) {
        for (int side = 0; side < 2; side++) {
            Neighbours *n = neighbours_of(pairs[i][side], &index_of, all);
            n->near[n->size++] = pairs[i][1 - side];
        }
    }
    for (int i = 0; i < 2 * count; i++) {
        int number = pairs[i / 2][i % 2];
        if (neighbours_of(number, &index_of, all)->size == 1) out[0] = number; /* an end */
    }
    out[1] = neighbours_of(out[0], &index_of, all)->near[0];
    for (int i = 2; i <= count; i++) {
        const Neighbours *n = neighbours_of(out[i - 1], &index_of, all);
        out[i] = n->near[0] == out[i - 2] ? n->near[1] : n->near[0];
    }
    map_free(&index_of);
    free(all);
}
