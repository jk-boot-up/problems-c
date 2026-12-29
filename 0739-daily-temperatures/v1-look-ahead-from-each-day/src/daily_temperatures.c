#include "daily_temperatures.h"

void daily_temperatures(const int *temperatures, int n, int *out) {
    for (int day = 0; day < n; day++) {
        int next = day + 1;
        while (next < n && temperatures[next] <= temperatures[day]) next++;
        out[day] = next < n ? next - day : 0;
    }
}
