#include "grid_queries.h"
#include "test.h"

TEST(examples) {
    int out[3];
    max_points(GRID(3, {1, 2, 3}, {2, 5, 7}, {3, 5, 1}), INTS(5, 6, 2), out);
    CHECK_ARR(out, 3, 5, 8, 1);
    max_points(GRID(3, {5, 2, 1}, {1, 1, 2}), INTS(3), out);
    CHECK_ARR(out, 1, 0);
    max_points(GRID(2, {1, 2}, {3, 4}), INTS(9, 5, 2), out);
    CHECK_ARR(out, 3, 4, 4, 1);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
