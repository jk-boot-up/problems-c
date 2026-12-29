#include "min_cost_in_time.h"
#include "test.h"

TEST(examples) {
    int edges[][3] = {{0, 1, 10}, {1, 2, 10}, {2, 5, 10}, {0, 3, 1}, {3, 4, 10}, {4, 5, 15}}, fees[] = {5, 1, 2, 20, 20, 3};
    CHECK_INT(11, min_cost(30, edges, 6, fees, 6));
    CHECK_INT(48, min_cost(29, edges, 6, fees, 6));
    CHECK_INT(-1, min_cost(25, edges, 6, fees, 6));
    CHECK_INT(7, min_cost(5, ROWS(3, {0, 1, 9}, {1, 0, 5}), INTS(3, 4)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
