#include "largest_color_value.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, largest_path_value("abaca", ROWS(2, {0, 1}, {0, 2}, {2, 3}, {3, 4})));
    CHECK_INT(-1, largest_path_value("a", ROWS(2, {0, 0})));
    CHECK_INT(1, largest_path_value("abc", NULL, 0));
    CHECK_INT(2, largest_path_value("aabb", ROWS(2, {0, 2}, {1, 2}, {2, 3})));
    CHECK_INT(-1, largest_path_value("aaaa", ROWS(2, {0, 1}, {1, 2}, {2, 1}, {2, 3})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
