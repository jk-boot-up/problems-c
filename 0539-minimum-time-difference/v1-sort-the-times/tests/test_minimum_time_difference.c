#include "minimum_time_difference.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, find_min_difference(STRS("23:59", "00:00")));
    CHECK_INT(0, find_min_difference(STRS("00:00", "23:59", "00:00")));
    CHECK_INT(147, find_min_difference(STRS("05:31", "22:08", "00:35")));
    CHECK_INT(720, find_min_difference(STRS("12:00", "00:00")));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
