#include "safest_path_in_grid.h"
#include "test.h"

TEST(examples) {
    int one[][3] = {{1, 0, 0}, {0, 0, 0}, {0, 0, 1}};
    CHECK_INT(0, maximum_safeness_factor(3, one));
    int two[][3] = {{0, 0, 1}, {0, 0, 0}, {0, 0, 0}};
    CHECK_INT(2, maximum_safeness_factor(3, two));
    int three[][4] = {{0, 0, 0, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}, {1, 0, 0, 0}};
    CHECK_INT(2, maximum_safeness_factor(4, three));
    int four[][1] = {{1}};
    CHECK_INT(0, maximum_safeness_factor(1, four));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
