#include "three_parts_minimum_cost.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, minimum_cost(INTS(1, 2, 3, 12)));
    CHECK_INT(12, minimum_cost(INTS(5, 4, 3)));
    CHECK_INT(12, minimum_cost(INTS(10, 3, 1, 1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
