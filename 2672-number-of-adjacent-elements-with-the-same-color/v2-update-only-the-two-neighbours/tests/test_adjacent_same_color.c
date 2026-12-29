#include "adjacent_same_color.h"
#include "test.h"

TEST(examples) {
    int out[5];
    color_the_array(4, ROWS(2, {0, 2}, {1, 2}, {3, 1}, {1, 1}, {2, 1}), out);
    CHECK_ARR(out, 5, 0, 1, 1, 0, 2);
    color_the_array(1, ROWS(2, {0, 100000}), out);
    CHECK_ARR(out, 1, 0);
    color_the_array(2, ROWS(2, {0, 3}, {1, 3}, {1, 3}), out);
    CHECK_ARR(out, 3, 0, 1, 1);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
