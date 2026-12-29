#include "vertices_to_reach_all.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[0,3]", find_smallest_set_of_vertices(6, ROWS(2, {0, 1}, {0, 2}, {2, 5}, {3, 4}, {4, 2})));
    CHECK_VEC("[0,2,3]", find_smallest_set_of_vertices(5, ROWS(2, {0, 1}, {2, 1}, {3, 1}, {1, 4}, {2, 4})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
