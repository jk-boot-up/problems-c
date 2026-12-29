#include "events_by_value.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(7, max_value(ROWS(3, {1, 2, 4}, {3, 4, 3}, {2, 3, 1}), 2));
    CHECK_INT(10, max_value(ROWS(3, {1, 2, 4}, {3, 4, 3}, {2, 3, 10}), 2));
    CHECK_INT(9, max_value(ROWS(3, {1, 1, 1}, {2, 2, 2}, {3, 3, 3}, {4, 4, 4}), 3));
    CHECK_INT(5, max_value(ROWS(3, {1, 3, 5}, {3, 5, 4}), 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
