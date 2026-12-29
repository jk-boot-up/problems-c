#include "time_map.h"
#include "test.h"

TEST(example) {
    TimeMap *m = time_map_create();
    time_map_set(m, "foo", "bar", 1);
    CHECK_STR("bar", time_map_get(m, "foo", 1));
    CHECK_STR("bar", time_map_get(m, "foo", 3));
    time_map_set(m, "foo", "bar2", 4);
    CHECK_STR("bar2", time_map_get(m, "foo", 4));
    CHECK_STR("bar2", time_map_get(m, "foo", 5));
    CHECK_STR("", time_map_get(m, "foo", 0));
    CHECK_STR("", time_map_get(m, "missing", 9));
    time_map_free(m);
}

int main(void) {
    RUN(example);
    return test_failures != 0;
}
