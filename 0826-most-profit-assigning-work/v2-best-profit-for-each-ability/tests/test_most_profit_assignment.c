#include "most_profit_assignment.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(100, max_profit_assignment((int[]){2, 4, 6, 8, 10}, (int[]){10, 20, 30, 40, 50}, 5, INTS(4, 5, 6, 7)));
    CHECK_INT(0, max_profit_assignment((int[]){85, 47, 57}, (int[]){24, 66, 99}, 3, INTS(40, 25, 25)));
    CHECK_INT(120, max_profit_assignment((int[]){5, 3, 5}, (int[]){10, 60, 20}, 3, INTS(9, 4, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
