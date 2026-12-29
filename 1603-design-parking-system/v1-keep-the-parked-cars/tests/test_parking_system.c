#include "parking_system.h"
#include "test.h"

TEST(example) {
    ParkingSystem *p = parking_system_create(1, 1, 0);
    CHECK(parking_system_add_car(p, 1));
    CHECK(parking_system_add_car(p, 2));
    CHECK(!parking_system_add_car(p, 3));
    CHECK(!parking_system_add_car(p, 1));
    parking_system_free(p);
}

int main(void) {
    RUN(example);
    return test_failures != 0;
}
