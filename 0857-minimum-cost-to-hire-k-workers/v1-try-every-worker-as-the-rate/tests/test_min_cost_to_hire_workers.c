#include "min_cost_to_hire_workers.h"
#include "test.h"

TEST(examples) {
    CHECK_NEAR(105.0, mincost_to_hire_workers((int[]){10, 20, 5}, (int[]){70, 50, 30}, 3, 2));
    CHECK_NEAR(30.66667, mincost_to_hire_workers((int[]){3, 1, 10, 10, 1}, (int[]){4, 8, 2, 2, 7}, 5, 3));
    CHECK_NEAR(7.0, mincost_to_hire_workers((int[]){4}, (int[]){7}, 1, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
