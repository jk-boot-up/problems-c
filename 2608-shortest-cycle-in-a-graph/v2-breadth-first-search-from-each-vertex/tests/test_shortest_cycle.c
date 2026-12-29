#include "shortest_cycle.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, find_shortest_cycle(7, ROWS(2, {0, 1}, {1, 2}, {2, 0}, {3, 4}, {4, 5}, {5, 6}, {6, 3})));
    CHECK_INT(-1, find_shortest_cycle(4, ROWS(2, {0, 1}, {0, 2})));
    CHECK_INT(4, find_shortest_cycle(6, ROWS(2, {0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {5, 0}, {1, 4})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
