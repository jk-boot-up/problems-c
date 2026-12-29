//// h
/* Returns the station from which a full circle is possible, or -1. */
int can_complete_circuit(const int *gas, const int *cost, int n);
//// v1
int can_complete_circuit(const int *gas, const int *cost, int n) {
    for (int start = 0; start < n; start++) {
        int tank = 0, legs = 0;
        while (legs < n) {
            int i = (start + legs) % n;
            tank += gas[i] - cost[i];
            if (tank < 0) break;
            legs++;
        }
        if (legs == n) return start;
    }
    return -1;
}
//// v2
int can_complete_circuit(const int *gas, const int *cost, int n) {
    int total = 0, tank = 0, start = 0;
    for (int i = 0; i < n; i++) {
        int diff = gas[i] - cost[i];
        total += diff;
        tank += diff;
        if (tank < 0) {
            start = i + 1;
            tank = 0;
        }
    }
    return total >= 0 ? start : -1;
}
//// test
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
