#include "min_cost_climbing_stairs.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(15, min_cost_climbing_stairs(INTS(10, 15, 20)));
    CHECK_INT(6, min_cost_climbing_stairs(INTS(1, 100, 1, 1, 1, 100, 1, 1, 100, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
