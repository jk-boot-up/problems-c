#include "two_best_events.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, max_two_events(ROWS(3, {1, 3, 2}, {4, 5, 2}, {2, 4, 3})));
    CHECK_INT(5, max_two_events(ROWS(3, {1, 3, 2}, {4, 5, 2}, {1, 5, 5})));
    CHECK_INT(8, max_two_events(ROWS(3, {1, 5, 3}, {1, 5, 1}, {6, 6, 5})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
