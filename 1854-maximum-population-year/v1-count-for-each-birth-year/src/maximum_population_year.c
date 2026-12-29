#include "maximum_population_year.h"

int maximum_population(int (*logs)[2], int n) {
    int best = 0, year = 0;
    for (int i = 0; i < n; i++) {
        int alive = 0, y = logs[i][0];
        for (int j = 0; j < n; j++) alive += logs[j][0] <= y && y < logs[j][1];
        if (alive > best || (alive == best && y < year)) {
            best = alive;
            year = y;
        }
    }
    return year;
}
