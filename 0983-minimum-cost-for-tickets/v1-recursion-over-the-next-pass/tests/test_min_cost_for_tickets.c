#include "min_cost_for_tickets.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(11, mincost_tickets(INTS(1, 4, 6, 7, 8, 20), (const int[]){2, 7, 15}));
    CHECK_INT(17, mincost_tickets(INTS(1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 30, 31), (const int[]){2, 7, 15}));
    CHECK_INT(2, mincost_tickets(INTS(5), (const int[]){2, 7, 15}));
    CHECK_INT(2, mincost_tickets(INTS(1, 2, 3, 300), (const int[]){9, 2, 1}));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
