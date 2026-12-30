//// h
/* An array that can be read as it was at earlier times. Release it with snapshot_array_free. */
typedef struct SnapshotArray SnapshotArray;

/* All values are 0 at first. */
SnapshotArray *snapshot_array_create(int length);
void snapshot_array_set(SnapshotArray *a, int index, int val);
/* Saves the current state and returns its number: 0, 1, 2, ... */
int snapshot_array_snap(SnapshotArray *a);
int snapshot_array_get(const SnapshotArray *a, int index, int snap_id);
void snapshot_array_free(SnapshotArray *a);
//// v1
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
//// v2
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
//// sub
`snap()` clones the whole array into a list. => `snap` copies the whole array into a list.
//// test
TEST(example) {
    SnapshotArray *a = snapshot_array_create(3);
    snapshot_array_set(a, 0, 5);
    CHECK_INT(0, snapshot_array_snap(a));
    snapshot_array_set(a, 0, 6);
    CHECK_INT(5, snapshot_array_get(a, 0, 0));
    CHECK_INT(1, snapshot_array_snap(a));
    CHECK_INT(2, snapshot_array_snap(a));
    snapshot_array_set(a, 0, 9);
    CHECK_INT(6, snapshot_array_get(a, 0, 2));
    CHECK_INT(0, snapshot_array_get(a, 1, 2));
    CHECK_INT(3, snapshot_array_snap(a));
    CHECK_INT(9, snapshot_array_get(a, 0, 3));
    snapshot_array_free(a);
}
