#include "snapshot_array.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

/* The values of one index: values.data[i] holds from the snapshot ids.data[i] on. */
typedef struct {
    Vec ids, values;
} History;

struct SnapshotArray {
    int length, snap_id;
    History history[];
};

SnapshotArray *snapshot_array_create(int length) {
    SnapshotArray *a = xcalloc(1, sizeof *a + (size_t)length * sizeof(History));
    a->length = length;
    return a;
}

void snapshot_array_set(SnapshotArray *a, int index, int val) {
    History *h = &a->history[index];
    if (h->ids.len > 0 && vec_top(&h->ids) == a->snap_id) {
        h->values.data[h->values.len - 1] = val;
        return;
    }
    vec_push(&h->ids, a->snap_id);
    vec_push(&h->values, val);
}

int snapshot_array_snap(SnapshotArray *a) { return a->snap_id++; }

int snapshot_array_get(const SnapshotArray *a, int index, int snap_id) {
    const History *h = &a->history[index];
    int lo = 0, hi = h->ids.len; /* count the entries that are not newer */
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (h->ids.data[mid] <= snap_id) lo = mid + 1; else hi = mid;
    }
    return lo == 0 ? 0 : h->values.data[lo - 1];
}

void snapshot_array_free(SnapshotArray *a) {
    for (int i = 0; i < a->length; i++) {
        vec_free(&a->history[i].ids);
        vec_free(&a->history[i].values);
    }
    free(a);
}
