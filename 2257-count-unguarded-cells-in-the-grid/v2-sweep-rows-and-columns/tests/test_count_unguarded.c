#include "count_unguarded.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(7, count_unguarded(4, 6, ROWS(2, {0, 0}, {1, 1}, {2, 3}), ROWS(2, {0, 1}, {2, 2}, {1, 4})));
    CHECK_INT(4, count_unguarded(3, 3, ROWS(2, {1, 1}), ROWS(2, {0, 1}, {1, 0}, {2, 1}, {1, 2})));
    CHECK_INT(0, count_unguarded(1, 3, ROWS(2, {0, 1}), NULL, 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
