#include "flood_fill.h"
#include "test.h"

TEST(examples) {
    int one[3][3] = {{1, 1, 1}, {1, 1, 0}, {1, 0, 1}}, two[2][3] = {{0}};
    flood_fill(3, 3, one, 1, 1, 2);
    CHECK_GRID(one, 2, 2, 2, 2, 2, 0, 2, 0, 1);
    flood_fill(2, 3, two, 0, 0, 0);
    CHECK_GRID(two, 0, 0, 0, 0, 0, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
