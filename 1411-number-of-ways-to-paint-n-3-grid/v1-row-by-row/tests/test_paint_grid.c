#include "paint_grid.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(12, num_of_ways(1));
    CHECK_INT(54, num_of_ways(2));
    CHECK_INT(246, num_of_ways(3));
    CHECK_INT(30228214, num_of_ways(5000));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
