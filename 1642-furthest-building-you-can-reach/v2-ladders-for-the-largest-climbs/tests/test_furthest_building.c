#include "furthest_building.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, furthest_building(INTS(4, 2, 7, 6, 9, 14, 12), 5, 1));
    CHECK_INT(7, furthest_building(INTS(4, 12, 2, 7, 3, 18, 20, 3, 19), 10, 2));
    CHECK_INT(3, furthest_building(INTS(14, 3, 19, 3), 17, 0));
    CHECK_INT(0, furthest_building(INTS(5), 0, 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
