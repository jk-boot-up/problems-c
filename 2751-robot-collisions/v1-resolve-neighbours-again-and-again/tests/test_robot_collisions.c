#include "robot_collisions.h"
#include "vec.h"
#include "test.h"

TEST(examples) {
    CHECK_VEC("[2,17,9,15,10]",
              survived_robots_healths((int[]){5, 4, 3, 2, 1}, (int[]){2, 17, 9, 15, 10}, "RRRRR", 5));
    CHECK_VEC("[14]", survived_robots_healths((int[]){3, 5, 2, 6}, (int[]){10, 10, 15, 12}, "RLRL", 4));
    CHECK_VEC("[]", survived_robots_healths((int[]){1, 2, 5, 6}, (int[]){10, 10, 11, 11}, "RLRL", 4));
    CHECK_VEC("[3]", survived_robots_healths((int[]){1, 2, 3}, (int[]){1, 2, 5}, "RRL", 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
