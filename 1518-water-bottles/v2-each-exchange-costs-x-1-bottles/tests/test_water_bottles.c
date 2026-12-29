#include "water_bottles.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(13, num_water_bottles(9, 3));
    CHECK_INT(19, num_water_bottles(15, 4));
    CHECK_INT(1, num_water_bottles(1, 2));
    CHECK_INT(3, num_water_bottles(2, 2));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
