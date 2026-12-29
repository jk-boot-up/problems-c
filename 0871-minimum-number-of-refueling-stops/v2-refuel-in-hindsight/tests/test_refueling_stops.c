#include "refueling_stops.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(0, min_refuel_stops(1, 1, NULL, 0));
    CHECK_INT(-1, min_refuel_stops(100, 1, ROWS(2, {10, 100})));
    CHECK_INT(2, min_refuel_stops(100, 10, ROWS(2, {10, 60}, {20, 30}, {30, 30}, {60, 40})));
    CHECK_INT(-1, min_refuel_stops(1000, 83, ROWS(2, {25, 27}, {36, 187}, {140, 186}, {378, 6}, {492, 202}, {517, 89},
                                                  {579, 234}, {673, 86}, {808, 53}, {954, 49})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
