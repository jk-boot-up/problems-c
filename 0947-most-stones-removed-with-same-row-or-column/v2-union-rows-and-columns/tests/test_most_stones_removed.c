#include "most_stones_removed.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, remove_stones(ROWS(2, {0, 0}, {0, 1}, {1, 0}, {1, 2}, {2, 1}, {2, 2})));
    CHECK_INT(3, remove_stones(ROWS(2, {0, 0}, {0, 2}, {1, 1}, {2, 0}, {2, 2})));
    CHECK_INT(0, remove_stones(ROWS(2, {0, 0})));
    CHECK_INT(1, remove_stones(ROWS(2, {5000, 1}, {5000, 9999})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
