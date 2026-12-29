#include "as_far_from_land.h"
#include "test.h"

TEST(examples) {
    int one[3][3] = {{1, 0, 1}, {0, 0, 0}, {1, 0, 1}}, two[3][3] = {{1, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    int land[2][2] = {{1, 1}, {1, 1}}, water[2][2] = {{0, 0}, {0, 0}};
    CHECK_INT(2, max_distance(3, one));
    CHECK_INT(4, max_distance(3, two));
    CHECK_INT(-1, max_distance(2, land));
    CHECK_INT(-1, max_distance(2, water));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
