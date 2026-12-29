#include "paint_grid_three_colors.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, color_the_grid(1, 1));
    CHECK_INT(6, color_the_grid(1, 2));
    CHECK_INT(580986, color_the_grid(5, 5));
    CHECK_INT(18, color_the_grid(2, 2));
    CHECK_INT(246, color_the_grid(3, 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
