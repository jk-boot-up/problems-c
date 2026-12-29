#include "furthest_point.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, furthest_distance_from_origin("L_RL__R"));
    CHECK_INT(5, furthest_distance_from_origin("_R__LL_"));
    CHECK_INT(7, furthest_distance_from_origin("_______"));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
