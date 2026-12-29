#include "total_cost_to_hire.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(11, total_cost(INTS(17, 12, 10, 2, 7, 2, 11, 20, 8), 3, 4));
    CHECK_INT(4, total_cost(INTS(1, 2, 4, 1), 3, 3));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
