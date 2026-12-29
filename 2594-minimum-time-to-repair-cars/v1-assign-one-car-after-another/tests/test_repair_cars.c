#include "repair_cars.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(16, repair_cars(INTS(4, 2, 3, 1), 10));
    CHECK_INT(16, repair_cars(INTS(5, 1, 8), 6));
    CHECK_INT(100000000000000, repair_cars(INTS(100), 1000000));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
