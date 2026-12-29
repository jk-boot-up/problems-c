#include "shift2_d_grid.h"
#include "test.h"

TEST(examples) {
    int grid[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    shift_grid(3, 3, grid, 9);
    CHECK_GRID(grid, 1, 2, 3, 4, 5, 6, 7, 8, 9);
    shift_grid(3, 3, grid, 1);
    CHECK_GRID(grid, 9, 1, 2, 3, 4, 5, 6, 7, 8);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
