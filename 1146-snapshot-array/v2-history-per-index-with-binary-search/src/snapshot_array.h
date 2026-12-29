#ifndef SNAPSHOT_ARRAY_H
#define SNAPSHOT_ARRAY_H

/* An array that can be read as it was at earlier times. Release it with snapshot_array_free. */
typedef struct SnapshotArray SnapshotArray;

/* All values are 0 at first. */
SnapshotArray *snapshot_array_create(int length);
void snapshot_array_set(SnapshotArray *a, int index, int val);
/* Saves the current state and returns its number: 0, 1, 2, ... */
int snapshot_array_snap(SnapshotArray *a);
int snapshot_array_get(const SnapshotArray *a, int index, int snap_id);
void snapshot_array_free(SnapshotArray *a);

#endif
