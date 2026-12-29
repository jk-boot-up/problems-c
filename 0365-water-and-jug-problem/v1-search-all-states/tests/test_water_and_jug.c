#include "water_and_jug.h"
#include "test.h"

TEST(examples) {
    CHECK(can_measure_water(3, 5, 4));
    CHECK(!can_measure_water(2, 6, 5));
    CHECK(can_measure_water(1, 2, 3));
    CHECK(!can_measure_water(1, 2, 4));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
