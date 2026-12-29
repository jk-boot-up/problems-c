#include "course_schedule.h"
#include "test.h"

TEST(possible) {
    CHECK(can_finish(2, ROWS(2, {1, 0})));
    CHECK(can_finish(4, ROWS(2, {1, 0}, {2, 0}, {3, 1}, {3, 2})));
}

TEST(cycle) {
    CHECK(!can_finish(2, ROWS(2, {1, 0}, {0, 1})));
    CHECK(!can_finish(3, ROWS(2, {0, 1}, {1, 2}, {2, 0})));
}

TEST(no_prerequisites) {
    CHECK(can_finish(3, NULL, 0));
}

int main(void) {
    RUN(possible);
    RUN(cycle);
    RUN(no_prerequisites);
    return test_failures != 0;
}
