#include "interval_intersections.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC2("[[1,2],[5,5],[8,10],[15,23],[24,24],[25,25]]",
               interval_intersection(ROWS(2, {0, 2}, {5, 10}, {13, 23}, {24, 25}), ROWS(2, {1, 5}, {8, 12}, {15, 24}, {25, 26})));
    CHECK_VEC2("[]", interval_intersection(ROWS(2, {1, 3}, {5, 9}), NULL, 0));
    CHECK_VEC2("[[3,5],[9,10]]", interval_intersection(ROWS(2, {1, 20}), ROWS(2, {3, 5}, {9, 10})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
