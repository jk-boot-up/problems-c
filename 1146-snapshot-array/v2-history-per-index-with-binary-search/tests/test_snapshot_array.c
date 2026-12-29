#include "snapshot_array.h"
#include "test.h"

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

int main(void) {
    RUN(example);
    return test_failures != 0;
}
