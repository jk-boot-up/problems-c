#include "underground_system.h"
#include "test.h"

TEST(example) {
    UndergroundSystem *u = underground_system_create();
    underground_system_check_in(u, 45, "Leyton", 3);
    underground_system_check_in(u, 32, "Paradise", 8);
    underground_system_check_in(u, 27, "Leyton", 10);
    underground_system_check_out(u, 45, "Waterloo", 15);
    underground_system_check_out(u, 27, "Waterloo", 20);
    underground_system_check_out(u, 32, "Cambridge", 22);
    CHECK_NEAR(14.0, underground_system_average_time(u, "Paradise", "Cambridge"));
    CHECK_NEAR(11.0, underground_system_average_time(u, "Leyton", "Waterloo"));
    underground_system_check_in(u, 10, "Leyton", 24);
    CHECK_NEAR(11.0, underground_system_average_time(u, "Leyton", "Waterloo"));
    underground_system_check_out(u, 10, "Waterloo", 38);
    CHECK_NEAR(12.0, underground_system_average_time(u, "Leyton", "Waterloo"));
    underground_system_free(u);
}

TEST(direction_matters_and_open_trips_are_released) {
    UndergroundSystem *u = underground_system_create();
    underground_system_check_in(u, 1, "A", 0);
    underground_system_check_out(u, 1, "B", 5);
    underground_system_check_in(u, 1, "B", 10);
    underground_system_check_out(u, 1, "A", 30);
    underground_system_check_in(u, 2, "A", 40);
    CHECK_NEAR(5.0, underground_system_average_time(u, "A", "B"));
    CHECK_NEAR(20.0, underground_system_average_time(u, "B", "A"));
    underground_system_free(u);
}

int main(void) {
    RUN(example);
    RUN(direction_matters_and_open_trips_are_released);
    return test_failures != 0;
}
