#include "rectangle_overlap.h"
#include "test.h"

TEST(examples) {
    CHECK(is_rectangle_overlap((int[]){0, 0, 2, 2}, (int[]){1, 1, 3, 3}));
    CHECK(!is_rectangle_overlap((int[]){0, 0, 1, 1}, (int[]){1, 0, 2, 1}));
    CHECK(!is_rectangle_overlap((int[]){0, 0, 1, 1}, (int[]){2, 2, 3, 3}));
    CHECK(is_rectangle_overlap((int[]){-1000000000, -1000000000, 1000000000, 1000000000}, (int[]){0, 0, 1, 1}));
    CHECK(!is_rectangle_overlap((int[]){0, 0, 5, 1}, (int[]){1, 2, 3, 4}));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
