#include "minimum_effort.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(8, minimum_effort(ROWS(2, {1, 2}, {2, 4}, {4, 8})));
    CHECK_INT(32, minimum_effort(ROWS(2, {1, 3}, {2, 4}, {10, 11}, {10, 12}, {8, 9})));
    CHECK_INT(27, minimum_effort(ROWS(2, {1, 7}, {2, 8}, {3, 9}, {4, 10}, {5, 11}, {6, 12})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
