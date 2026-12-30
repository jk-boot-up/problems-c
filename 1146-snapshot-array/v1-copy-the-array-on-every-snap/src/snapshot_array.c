#include "snapshot_array.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

struct SnapshotArray {
    int length;
    int *current;
    Vec2 copies;
};

SnapshotArray *snapshot_array_create(int length) {
    SnapshotArray *a = xcalloc(1, sizeof *a);
    a->length = length;
    a->current = xcalloc((size_t)length, sizeof *a->current);
    return a;
}

void snapshot_array_set(SnapshotArray *a, int index, int val) { a->current[index] = val; }

int snapshot_array_snap(SnapshotArray *a) {
    vec2_push(&a->copies, vec_copy(a->current, a->length));
    return a->copies.len - 1;
}

int snapshot_array_get(const SnapshotArray *a, int index, int snap_id) { return a->copies.data[snap_id].data[index]; }

void snapshot_array_free(SnapshotArray *a) {
    free(a->current);
    vec2_free(&a->copies);
    free(a);
}
