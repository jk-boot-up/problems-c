#include "longest_increasing_path.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, longest_increasing_path(GRID(3, {9, 9, 4}, {6, 6, 8}, {2, 1, 1})));
    CHECK_INT(4, longest_increasing_path(GRID(3, {3, 4, 5}, {3, 2, 6}, {2, 2, 1})));
    CHECK_INT(1, longest_increasing_path(GRID(1, {1})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
