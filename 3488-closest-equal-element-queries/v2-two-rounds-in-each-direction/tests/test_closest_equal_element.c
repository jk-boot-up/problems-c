#include "closest_equal_element.h"
#include "test.h"

TEST(examples) {
    int out[4];
    solve_queries(INTS(1, 3, 1, 4, 1, 3, 2), INTS(0, 3, 5), out);
    CHECK_ARR(out, 3, 2, -1, 3);
    solve_queries(INTS(1, 2, 3, 4), INTS(0, 1, 2, 3), out);
    CHECK_ARR(out, 4, -1, -1, -1, -1);
    solve_queries(INTS(6, 6), INTS(0, 1), out);
    CHECK_ARR(out, 2, 1, 1);
    solve_queries(INTS(5, 2, 3, 5), INTS(3), out);
    CHECK_ARR(out, 1, 1);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
