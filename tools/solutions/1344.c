//// h
/* Returns the smaller angle between both hands of a clock in degrees; hour is from 1 to 12, minutes from 0 to 59. */
double angle_clock(int hour, int minutes);
//// v1
double angle_clock(int hour, int minutes) {
    int minute_hand = 0, hour_hand = 0; /* in half degrees */
    for (int i = 0; i < 60 * hour + minutes; i++) {
        minute_hand = (minute_hand + 12) % 720;
        hour_hand = (hour_hand + 1) % 720;
    }
    int difference = abs(hour_hand - minute_hand);
    return imin(difference, 720 - difference) / 2.0;
}
//// v2
double angle_clock(int hour, int minutes) {
    double minute_hand = minutes * 6, hour_hand = hour % 12 * 30 + minutes * 0.5;
    double difference = fabs(hour_hand - minute_hand);
    return fmin(difference, 360 - difference);
}
//// test
TEST(examples) {
    CHECK_NEAR(165.0, angle_clock(12, 30));
    CHECK_NEAR(75.0, angle_clock(3, 30));
    CHECK_NEAR(7.5, angle_clock(3, 15));
    CHECK_NEAR(0.0, angle_clock(12, 0));
    CHECK_NEAR(76.5, angle_clock(1, 57));
}
