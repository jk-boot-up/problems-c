#include "gas_station.h"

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
