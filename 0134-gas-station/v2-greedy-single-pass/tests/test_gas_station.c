#include "gas_station.h"
#include "test.h"

TEST(example1) {
    int gas[] = {1, 2, 3, 4, 5}, cost[] = {3, 4, 5, 1, 2};
    CHECK_INT(3, can_complete_circuit(gas, cost, 5));
}

TEST(impossible) {
    int gas[] = {2, 3, 4}, cost[] = {3, 4, 3};
    CHECK_INT(-1, can_complete_circuit(gas, cost, 3));
}

TEST(single_station) {
    CHECK_INT(0, can_complete_circuit((int[]){5}, (int[]){4}, 1));
}

int main(void) {
    RUN(example1);
    RUN(impossible);
    RUN(single_station);
    return test_failures != 0;
}
