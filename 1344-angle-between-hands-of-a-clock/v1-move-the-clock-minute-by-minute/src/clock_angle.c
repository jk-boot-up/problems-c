#include "clock_angle.h"

#include <stdlib.h>

#include "util.h"

double angle_clock(int hour, int minutes) {
    int minute_hand = 0, hour_hand = 0; /* in half degrees */
    for (int i = 0; i < 60 * hour + minutes; i++) {
        minute_hand = (minute_hand + 12) % 720;
        hour_hand = (hour_hand + 1) % 720;
    }
    int difference = abs(hour_hand - minute_hand);
    return imin(difference, 720 - difference) / 2.0;
}
