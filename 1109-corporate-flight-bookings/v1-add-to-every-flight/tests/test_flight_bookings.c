#include "flight_bookings.h"
#include "test.h"

TEST(examples) {
    int seats[5];
    corp_flight_bookings(ROWS(3, {1, 2, 10}, {2, 3, 20}, {2, 5, 25}), 5, seats);
    CHECK_ARR(seats, 5, 10, 55, 45, 25, 25);
    corp_flight_bookings(ROWS(3, {1, 2, 10}, {2, 2, 15}), 2, seats);
    CHECK_ARR(seats, 2, 10, 25);
    corp_flight_bookings(ROWS(3, {2, 2, 7}), 3, seats);
    CHECK_ARR(seats, 3, 0, 7, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
