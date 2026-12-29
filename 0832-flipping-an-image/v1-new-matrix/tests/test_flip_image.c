#include "flip_image.h"
#include "test.h"

TEST(examples) {
    int a[][3] = {{1, 1, 0}, {1, 0, 1}, {0, 0, 0}};
    int b[][4] = {{1, 1, 0, 0}, {1, 0, 0, 1}, {0, 1, 1, 1}, {1, 0, 1, 0}};
    flip_and_invert_image(3, a);
    CHECK_GRID(a, 1, 0, 0, 0, 1, 0, 1, 1, 1);
    flip_and_invert_image(4, b);
    CHECK_GRID(b, 1, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 1, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
