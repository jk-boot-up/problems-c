#include "pacific_atlantic_water_flow.h"
#include "vec.h"
#include "test.h"

TEST(example) {
    CHECK_VEC2("[[0,4],[1,3],[1,4],[2,2],[3,0],[3,1],[4,0]]",
               pacific_atlantic(GRID(5, {1, 2, 2, 3, 5}, {3, 2, 3, 4, 4}, {2, 4, 5, 3, 1}, {6, 7, 1, 4, 5}, {5, 1, 1, 2, 4})));
}

TEST(single) {
    CHECK_VEC2("[[0,0]]", pacific_atlantic(GRID(1, {1})));
}

int main(void) {
    RUN(example);
    RUN(single);
    return test_failures != 0;
}
