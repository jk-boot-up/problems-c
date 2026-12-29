#include "hamming_distance.h"
#include "test.h"

TEST(distance) {
    CHECK_INT(2, hamming_distance(1, 4));
    CHECK_INT(1, hamming_distance(3, 1));
    CHECK_INT(0, hamming_distance(0, 0));
    CHECK_INT(31, hamming_distance(0, INT_MAX));
    CHECK_INT(0, hamming_distance(7, 7));
    CHECK_INT(2, hamming_distance(93, 73));
}

int main(void) {
    RUN(distance);
    return test_failures != 0;
}
