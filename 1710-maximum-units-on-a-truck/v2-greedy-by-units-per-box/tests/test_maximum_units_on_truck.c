#include "maximum_units_on_truck.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(8, maximum_units(ROWS(2, {1, 3}, {2, 2}, {3, 1}), 4));
    CHECK_INT(91, maximum_units(ROWS(2, {5, 10}, {2, 5}, {4, 7}, {3, 9}), 10));
    CHECK_INT(10, maximum_units(ROWS(2, {1, 3}, {2, 2}, {3, 1}), 100));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
