#include "skyline.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC2("[[2,10],[3,15],[7,12],[12,0],[15,10],[20,8],[24,0]]",
               get_skyline(ROWS(3, {2, 9, 10}, {3, 7, 15}, {5, 12, 12}, {15, 20, 10}, {19, 24, 8})));
    CHECK_VEC2("[[0,3],[5,0]]", get_skyline(ROWS(3, {0, 2, 3}, {2, 5, 3})));
}

TEST(nested) {
    CHECK_VEC2("[[1,5],[10,0]]", get_skyline(ROWS(3, {1, 10, 5}, {2, 3, 4})));
    CHECK_VEC2("[[1,3],[2,0]]", get_skyline(ROWS(3, {1, 2, 1}, {1, 2, 2}, {1, 2, 3})));
}

int main(void) {
    RUN(examples);
    RUN(nested);
    return test_failures != 0;
}
