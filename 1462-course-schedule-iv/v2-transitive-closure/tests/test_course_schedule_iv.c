#include "course_schedule_iv.h"
#include "test.h"

TEST(examples) {
    bool out[2];
    check_if_prerequisite(2, ROWS(2, {1, 0}), ROWS(2, {0, 1}, {1, 0}), out);
    CHECK(!out[0] && out[1]);
    check_if_prerequisite(2, NULL, 0, ROWS(2, {1, 0}, {0, 1}), out);
    CHECK(!out[0] && !out[1]);
    check_if_prerequisite(3, ROWS(2, {1, 2}, {1, 0}, {2, 0}), ROWS(2, {1, 0}, {1, 2}), out);
    CHECK(out[0] && out[1]);
    check_if_prerequisite(4, ROWS(2, {0, 1}, {1, 2}, {2, 3}), ROWS(2, {0, 3}, {3, 0}), out);
    CHECK(out[0] && !out[1]);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
