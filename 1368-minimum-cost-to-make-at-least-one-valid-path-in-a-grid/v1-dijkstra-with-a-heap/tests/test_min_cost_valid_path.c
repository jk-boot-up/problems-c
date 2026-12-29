#include "min_cost_valid_path.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, min_cost(GRID(4, {1, 1, 1, 1}, {2, 2, 2, 2}, {1, 1, 1, 1}, {2, 2, 2, 2})));
    CHECK_INT(0, min_cost(GRID(3, {1, 1, 3}, {3, 2, 2}, {1, 1, 4})));
    CHECK_INT(1, min_cost(GRID(2, {1, 2}, {4, 3})));
    CHECK_INT(0, min_cost(GRID(1, {4})));
}

TEST(large_grid) {
    enum { SIZE = 40 };
    int grid[SIZE][SIZE];
    unsigned seed = 2;
    for (int i = 0; i < SIZE * SIZE; i++) {
        seed = seed * 1103515245u + 12345u;
        grid[i / SIZE][i % SIZE] = 1 + (int)(seed / 65536 % 4);
    }
    int cost = min_cost(SIZE, SIZE, grid);
    CHECK(cost > 0 && cost < 2 * SIZE);
}

int main(void) {
    RUN(examples);
    RUN(large_grid);
    return test_failures != 0;
}
