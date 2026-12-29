#include "largest_rectangle_histogram.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(10, largest_rectangle_area(INTS(2, 1, 5, 6, 2, 3)));
    CHECK_INT(4, largest_rectangle_area(INTS(2, 4)));
}

TEST(flat) {
    CHECK_INT(9, largest_rectangle_area(INTS(3, 3, 3)));
}

int main(void) {
    RUN(examples);
    RUN(flat);
    return test_failures != 0;
}
