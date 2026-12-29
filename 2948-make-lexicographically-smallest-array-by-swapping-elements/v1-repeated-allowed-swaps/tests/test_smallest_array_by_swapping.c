#include "smallest_array_by_swapping.h"
#include "test.h"

TEST(examples) {
    int out[6];
    lexicographically_smallest_array(INTS(1, 5, 3, 9, 8), 2, out);
    CHECK_ARR(out, 5, 1, 3, 5, 8, 9);
    lexicographically_smallest_array(INTS(1, 7, 6, 18, 2, 1), 3, out);
    CHECK_ARR(out, 6, 1, 6, 7, 18, 1, 2);
    lexicographically_smallest_array(INTS(1, 7, 28, 19, 10), 3, out);
    CHECK_ARR(out, 5, 1, 7, 28, 19, 10);
    lexicographically_smallest_array(INTS(5), 1, out);
    CHECK_ARR(out, 1, 5);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
