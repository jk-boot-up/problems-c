#include "meeting_rooms_iii.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(0, most_booked(2, ROWS(2, {0, 10}, {1, 5}, {2, 7}, {3, 4})));
    CHECK_INT(1, most_booked(3, ROWS(2, {1, 20}, {2, 10}, {3, 5}, {4, 9}, {6, 8})));
    CHECK_INT(0, most_booked(4, ROWS(2, {18, 19}, {3, 12}, {17, 19}, {2, 13}, {7, 10})));
    CHECK_INT(0, most_booked(1, ROWS(2, {5, 6})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
