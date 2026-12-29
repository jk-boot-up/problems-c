#include "making_a_large_island.h"
#include "test.h"

TEST(examples) {
    int one[2][2] = {{1, 0}, {0, 1}}, two[2][2] = {{1, 1}, {1, 0}}, full[2][2] = {{1, 1}, {1, 1}}, water[1][1] = {{0}};
    int three[3][3] = {{1, 1, 0}, {1, 0, 1}, {0, 1, 0}};
    CHECK_INT(3, largest_island(2, one));
    CHECK_INT(4, largest_island(2, two));
    CHECK_INT(4, largest_island(2, full));
    CHECK_INT(1, largest_island(1, water));
    CHECK_INT(6, largest_island(3, three));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
