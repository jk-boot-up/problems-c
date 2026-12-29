#include "two_city_scheduling.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(110, two_city_sched_cost(ROWS(2, {10, 20}, {30, 200}, {400, 50}, {30, 20})));
    CHECK_INT(1859, two_city_sched_cost(ROWS(2, {259, 770}, {448, 54}, {926, 667}, {184, 139}, {840, 118}, {577, 469})));
    CHECK_INT(3086, two_city_sched_cost(ROWS(2, {515, 563}, {451, 713}, {537, 709}, {343, 819}, {855, 779}, {457, 60}, {650, 359}, {631, 42})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
