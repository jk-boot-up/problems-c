#include "rectangle_area.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(45, compute_area(-3, 0, 3, 4, 0, -1, 9, 2));
    CHECK_INT(16, compute_area(-2, -2, 2, 2, -2, -2, 2, 2));
    CHECK_INT(2, compute_area(0, 0, 1, 1, 2, 2, 3, 3));
    CHECK_INT(2, compute_area(0, 0, 1, 1, 1, 0, 2, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
