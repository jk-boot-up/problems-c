#include "minimum_cost_walk.h"
#include "test.h"

TEST(examples) {
    int out[2];
    minimum_cost(5, ROWS(3, {0, 1, 7}, {1, 3, 7}, {1, 2, 1}), ROWS(2, {0, 3}, {3, 4}), out);
    CHECK_ARR(out, 2, 1, -1);
    minimum_cost(3, ROWS(3, {0, 2, 7}, {0, 1, 15}, {1, 2, 6}, {1, 2, 1}), ROWS(2, {1, 2}), out);
    CHECK_ARR(out, 1, 0);
    minimum_cost(2, NULL, 0, ROWS(2, {0, 1}), out);
    CHECK_ARR(out, 1, -1);
    minimum_cost(4, ROWS(3, {0, 1, 6}, {2, 3, 12}, {3, 2, 5}), ROWS(2, {0, 1}, {2, 3}), out);
    CHECK_ARR(out, 2, 6, 4);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
