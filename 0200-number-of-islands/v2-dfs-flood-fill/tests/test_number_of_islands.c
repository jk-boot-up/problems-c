#include "number_of_islands.h"
#include "test.h"

TEST(one_island) {
    CHECK_INT(1, num_islands(CGRID(5, "11110", "11010", "11000", "00000")));
}

TEST(three_islands) {
    CHECK_INT(3, num_islands(CGRID(5, "11000", "11000", "00100", "00011")));
}

TEST(no_land) {
    CHECK_INT(0, num_islands(CGRID(3, "000")));
}

int main(void) {
    RUN(one_island);
    RUN(three_islands);
    RUN(no_land);
    return test_failures != 0;
}
