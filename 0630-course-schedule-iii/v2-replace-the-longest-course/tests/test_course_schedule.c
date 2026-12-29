#include "course_schedule.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, schedule_course(ROWS(2, {100, 200}, {200, 1300}, {1000, 1250}, {2000, 3200})));
    CHECK_INT(1, schedule_course(ROWS(2, {1, 2})));
    CHECK_INT(0, schedule_course(ROWS(2, {3, 2}, {4, 3})));
    CHECK_INT(4, schedule_course(ROWS(2, {5, 5}, {4, 6}, {2, 6}, {1, 8}, {3, 10})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
