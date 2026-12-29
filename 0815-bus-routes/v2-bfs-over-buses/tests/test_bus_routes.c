#include "bus_routes.h"
#include "vec.h"
#include "test.h"

#define STOPS(...) {.data = (int[]){__VA_ARGS__}, .len = COUNT(int, __VA_ARGS__)}

TEST(examples) {
    Vec one[] = {STOPS(1, 2, 7), STOPS(3, 6, 7)}, two[] = {STOPS(7, 12), STOPS(4, 5, 15), STOPS(6), STOPS(15, 19), STOPS(9, 12, 13)};
    Vec three[] = {STOPS(1, 2)}, four[] = {STOPS(1, 2), STOPS(2, 3), STOPS(3, 4)};
    CHECK_INT(2, num_buses_to_destination(one, 2, 1, 6));
    CHECK_INT(-1, num_buses_to_destination(two, 5, 15, 12));
    CHECK_INT(0, num_buses_to_destination(three, 1, 5, 5));
    CHECK_INT(3, num_buses_to_destination(four, 3, 1, 4));
    CHECK_INT(-1, num_buses_to_destination(four, 3, 9, 4));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
