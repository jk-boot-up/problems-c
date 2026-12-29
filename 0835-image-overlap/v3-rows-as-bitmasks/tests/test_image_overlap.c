#include "image_overlap.h"
#include "test.h"

TEST(examples) {
    int a[][3] = {{1, 1, 0}, {0, 1, 0}, {0, 1, 0}}, b[][3] = {{0, 0, 0}, {0, 1, 1}, {0, 0, 1}};
    int c[][1] = {{1}}, d[][1] = {{0}};
    int e[][3] = {{1, 0, 0}, {0, 0, 0}, {0, 1, 0}}, f[][3] = {{0, 1, 0}, {0, 0, 0}, {0, 0, 1}};
    CHECK_INT(3, largest_overlap(3, a, b));
    CHECK_INT(1, largest_overlap(1, c, c));
    CHECK_INT(0, largest_overlap(1, d, d));
    CHECK_INT(2, largest_overlap(3, e, f));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
