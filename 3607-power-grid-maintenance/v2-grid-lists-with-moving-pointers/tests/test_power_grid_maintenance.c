#include "power_grid_maintenance.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[3,2,3]", process_queries(5, ROWS(2, {1, 2}, {2, 3}, {3, 4}, {4, 5}),
                                         ROWS(2, {1, 3}, {2, 1}, {1, 1}, {2, 2}, {1, 2})));
    CHECK_VEC("[1,-1]", process_queries(3, NULL, 0, ROWS(2, {1, 1}, {2, 1}, {1, 1})));
    CHECK_VEC("[4,4,-1]", process_queries(4, ROWS(2, {1, 3}, {4, 2}), ROWS(2, {2, 2}, {1, 2}, {1, 4}, {2, 4}, {1, 2})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
