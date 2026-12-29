#include "common_elements.h"
#include "test.h"

TEST(examples) {
    int out[2];
    find_intersection_values(INTS(2, 3, 2), INTS(1, 2), out);
    CHECK_ARR(out, 2, 2, 1);
    find_intersection_values(INTS(4, 3, 2, 3, 1), INTS(2, 2, 5, 2, 3, 6), out);
    CHECK_ARR(out, 2, 3, 4);
    find_intersection_values(INTS(3, 4, 2, 3), INTS(1, 5), out);
    CHECK_ARR(out, 2, 0, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
