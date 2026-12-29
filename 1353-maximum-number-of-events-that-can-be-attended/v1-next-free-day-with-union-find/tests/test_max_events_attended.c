#include "max_events_attended.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, max_events(ROWS(2, {1, 2}, {2, 3}, {3, 4})));
    CHECK_INT(4, max_events(ROWS(2, {1, 2}, {2, 3}, {3, 4}, {1, 2})));
    CHECK_INT(4, max_events(ROWS(2, {1, 4}, {4, 4}, {2, 2}, {3, 4}, {1, 1})));
    CHECK_INT(1, max_events(ROWS(2, {5, 5}, {5, 5})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
