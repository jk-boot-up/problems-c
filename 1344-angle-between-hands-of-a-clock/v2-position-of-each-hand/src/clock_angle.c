#include "clock_angle.h"

#include <math.h>

double angle_clock(int hour, int minutes) {
    double minute_hand = minutes * 6, hour_hand = hour % 12 * 30 + minutes * 0.5;
    double difference = fabs(hour_hand - minute_hand);
    return fmin(difference, 360 - difference);
}
