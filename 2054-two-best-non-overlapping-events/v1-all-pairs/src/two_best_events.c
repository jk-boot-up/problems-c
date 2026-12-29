#include "two_best_events.h"

#include "util.h"

int max_two_events(int (*events)[3], int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        best = imax(best, events[i][2]);
        for (int j = 0; j < n; j++) {
            if (events[i][1] < events[j][0]) best = imax(best, events[i][2] + events[j][2]);
        }
    }
    return best;
}
