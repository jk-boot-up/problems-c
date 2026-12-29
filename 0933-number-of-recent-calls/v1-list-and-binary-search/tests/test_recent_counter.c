#include "recent_counter.h"
#include "test.h"

TEST(example) {
    RecentCounter *r = recent_counter_create();
    CHECK_INT(1, recent_counter_ping(r, 1));
    CHECK_INT(2, recent_counter_ping(r, 100));
    CHECK_INT(3, recent_counter_ping(r, 3001));
    CHECK_INT(3, recent_counter_ping(r, 3002));
    recent_counter_free(r);
}

TEST(full_window) {
    RecentCounter *r = recent_counter_create();
    for (int t = 1; t <= 10000; t++) CHECK_INT(t < 3001 ? t : 3001, recent_counter_ping(r, t));
    recent_counter_free(r);
}

int main(void) {
    RUN(example);
    RUN(full_window);
    return test_failures != 0;
}
