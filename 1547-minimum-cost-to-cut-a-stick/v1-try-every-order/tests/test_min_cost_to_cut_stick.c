#include "min_cost_to_cut_stick.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(16, min_cost(7, INTS(1, 3, 4, 5)));
    CHECK_INT(22, min_cost(9, INTS(5, 6, 1, 4, 2)));
    CHECK_INT(2, min_cost(2, INTS(1)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
